package dev.guikit.app;

import android.app.Activity;
import android.app.NativeActivity;
import android.content.ClipData;
import android.content.ClipboardManager;
import android.content.Context;
import android.content.Intent;
import android.content.pm.ActivityInfo;
import android.content.pm.PackageManager;
import android.content.res.Configuration;
import android.database.Cursor;
import android.graphics.Insets;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.os.FileObserver;
import android.provider.OpenableColumns;
import android.text.InputType;
import android.util.DisplayMetrics;
import android.view.DisplayCutout;
import android.view.KeyEvent;
import android.view.View;
import android.view.ViewGroup;
import android.view.Window;
import android.view.WindowInsets;
import android.view.WindowManager;
import android.view.inputmethod.BaseInputConnection;
import android.view.inputmethod.EditorInfo;
import android.view.inputmethod.InputConnection;
import android.view.inputmethod.InputMethodManager;
import android.widget.FrameLayout;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.io.OutputStream;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.Map;
import java.util.concurrent.ConcurrentHashMap;

/**
 * Zero-dependency Android wrapper around {@link NativeActivity} for {@code guikit::native}.
 * Dynamically loads the target library from {@code android.app.lib_name} metadata, and provides
 * soft keyboard IME text/composition/key actions, system clipboard, Dark/Light mode detection,
 * physical DPI metrics, edge-to-edge {@link WindowInsets} (cutout + bars + IME occlusion),
 * bidirectional Storage Access Framework (SAF) file dialogs, and external URL launching.
 */
public class GuiKitActivity extends NativeActivity {

    private static volatile boolean sLibraryLoaded = false;

    private static native void nativeOnWindowInsetsChanged(
            int leftPx, int topPx, int rightPx, int bottomPx, int imeBottomPx);
    private static native void nativeOnTextInput(String utf8Text);
    private static native void nativeOnTextComposition(
            String preeditUtf8, int cursorByte, int selectionBytes);
    private static native void nativeOnKeyAction(int keyCode, boolean pressed);
    private static native void nativeOnFileDialogResult(int requestId, String[] paths);

    private static final int REQ_SAF_OPEN_BASE = 10000;
    private static final int REQ_SAF_SAVE_BASE = 20000;

    private ImeProxyView mImeView;
    private File mStagingDir;
    private FileObserver mSaveObserver;
    private final ConcurrentHashMap<String, Uri> mSaveTargetUris = new ConcurrentHashMap<>();

    private void ensureNativeLibraryLoaded() {
        if (sLibraryLoaded) {
            return;
        }
        synchronized (GuiKitActivity.class) {
            if (sLibraryLoaded) {
                return;
            }
            String libName = "main";
            try {
                ActivityInfo ai = getPackageManager().getActivityInfo(
                        getComponentName(), PackageManager.GET_META_DATA);
                if (ai.metaData != null) {
                    String configured = ai.metaData.getString("android.app.lib_name");
                    if (configured != null && !configured.isEmpty()) {
                        libName = configured;
                    }
                }
            } catch (Exception ignored) {
            }
            System.loadLibrary(libName);
            sLibraryLoaded = true;
        }
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        ensureNativeLibraryLoaded();

        Window window = getWindow();
        if (window != null) {
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.P) {
                WindowManager.LayoutParams lp = window.getAttributes();
                lp.layoutInDisplayCutoutMode =
                        WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
                window.setAttributes(lp);
            }
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
                window.setDecorFitsSystemWindows(false);
            } else {
                View decor = window.getDecorView();
                decor.setSystemUiVisibility(
                        View.SYSTEM_UI_FLAG_LAYOUT_STABLE
                                | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                                | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION);
            }
        }

        super.onCreate(savedInstanceState);

        mStagingDir = new File(getCacheDir(), "saf_staging");
        //noinspection ResultOfMethodCallIgnored
        mStagingDir.mkdirs();
        startSaveStagingObserver();

        mImeView = new ImeProxyView(this);
        addContentView(mImeView, new FrameLayout.LayoutParams(1, 1));

        if (window != null) {
            View decor = window.getDecorView();
            decor.setOnApplyWindowInsetsListener((v, insets) -> {
                dispatchInsets(insets);
                return insets;
            });
            decor.requestApplyInsets();
        }
    }

    @Override
    protected void onPause() {
        flushStagedWrites();
        super.onPause();
    }

    @Override
    protected void onDestroy() {
        if (mSaveObserver != null) {
            mSaveObserver.stopWatching();
            mSaveObserver = null;
        }
        flushStagedWrites();
        super.onDestroy();
    }

    @SuppressWarnings("deprecation")
    private void startSaveStagingObserver() {
        if (mStagingDir == null) {
            return;
        }
        final int mask = FileObserver.CLOSE_WRITE | FileObserver.MOVED_TO;
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.Q) {
            mSaveObserver = new FileObserver(mStagingDir, mask) {
                @Override
                public void onEvent(int event, String path) {
                    if (path != null) {
                        syncStagedFileToUri(new File(mStagingDir, path));
                    }
                }
            };
        } else {
            mSaveObserver = new FileObserver(mStagingDir.getAbsolutePath(), mask) {
                @Override
                public void onEvent(int event, String path) {
                    if (path != null) {
                        syncStagedFileToUri(new File(mStagingDir, path));
                    }
                }
            };
        }
        mSaveObserver.startWatching();
    }

    private void syncStagedFileToUri(File localFile) {
        if (localFile == null || !localFile.isFile()) {
            return;
        }
        Uri targetUri = mSaveTargetUris.get(localFile.getAbsolutePath());
        if (targetUri == null) {
            return;
        }
        try (InputStream in = new FileInputStream(localFile);
             OutputStream out = getContentResolver().openOutputStream(targetUri, "wt")) {
            if (out != null) {
                byte[] buf = new byte[16384];
                int n;
                while ((n = in.read(buf)) > 0) {
                    out.write(buf, 0, n);
                }
                out.flush();
            }
        } catch (Exception ignored) {
        }
    }

    public void flushStagedWrites() {
        for (Map.Entry<String, Uri> entry : mSaveTargetUris.entrySet()) {
            syncStagedFileToUri(new File(entry.getKey()));
        }
    }

    private void dispatchInsets(WindowInsets insets) {
        if (insets == null) {
            return;
        }
        int left = 0;
        int top = 0;
        int right = 0;
        int bottom = 0;
        int imeBottom = 0;

        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
            Insets sys = insets.getInsets(
                    WindowInsets.Type.systemBars() | WindowInsets.Type.displayCutout());
            Insets ime = insets.getInsets(WindowInsets.Type.ime());
            left = sys.left;
            top = sys.top;
            right = sys.right;
            bottom = sys.bottom;
            imeBottom = ime.bottom;
        } else {
            left = insets.getSystemWindowInsetLeft();
            top = insets.getSystemWindowInsetTop();
            right = insets.getSystemWindowInsetRight();
            bottom = insets.getSystemWindowInsetBottom();
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.P) {
                DisplayCutout cutout = insets.getDisplayCutout();
                if (cutout != null) {
                    left = Math.max(left, cutout.getSafeInsetLeft());
                    top = Math.max(top, cutout.getSafeInsetTop());
                    right = Math.max(right, cutout.getSafeInsetRight());
                    bottom = Math.max(bottom, cutout.getSafeInsetBottom());
                }
            }
            DisplayMetrics dm = getResources().getDisplayMetrics();
            if (dm != null && bottom > dm.heightPixels / 5) {
                imeBottom = bottom;
            }
        }
        nativeOnWindowInsetsChanged(left, top, right, bottom, imeBottom);
    }

    // --- Called from C++ via JNI ---

    public void showSoftKeyboard(
            final boolean show, final int xPx, final int yPx, final int wPx, final int hPx) {
        runOnUiThread(() -> {
            if (mImeView == null) {
                return;
            }
            InputMethodManager imm =
                    (InputMethodManager) getSystemService(Context.INPUT_METHOD_SERVICE);
            if (imm == null) {
                return;
            }
            if (show) {
                ViewGroup.LayoutParams rawLp = mImeView.getLayoutParams();
                if (rawLp instanceof FrameLayout.LayoutParams) {
                    FrameLayout.LayoutParams lp = (FrameLayout.LayoutParams) rawLp;
                    lp.leftMargin = Math.max(0, xPx);
                    lp.topMargin = Math.max(0, yPx);
                    lp.width = Math.max(1, wPx);
                    lp.height = Math.max(1, hPx);
                    mImeView.setLayoutParams(lp);
                }
                mImeView.requestFocus();
                imm.showSoftInput(mImeView, 0);
            } else {
                imm.hideSoftInputFromWindow(mImeView.getWindowToken(), 0);
                mImeView.clearFocus();
            }
        });
    }

    public String getClipboardText() {
        final String[] holder = new String[] {""};
        final Object lock = new Object();
        runOnUiThread(() -> {
            try {
                ClipboardManager cm =
                        (ClipboardManager) getSystemService(Context.CLIPBOARD_SERVICE);
                if (cm != null && cm.hasPrimaryClip()) {
                    ClipData clip = cm.getPrimaryClip();
                    if (clip != null && clip.getItemCount() > 0) {
                        CharSequence cs = clip.getItemAt(0).coerceToText(GuiKitActivity.this);
                        if (cs != null) {
                            holder[0] = cs.toString();
                        }
                    }
                }
            } finally {
                synchronized (lock) {
                    lock.notifyAll();
                }
            }
        });
        synchronized (lock) {
            try {
                lock.wait(150);
            } catch (InterruptedException ignored) {
                Thread.currentThread().interrupt();
            }
        }
        return holder[0];
    }

    public void setClipboardText(final String text) {
        runOnUiThread(() -> {
            ClipboardManager cm =
                    (ClipboardManager) getSystemService(Context.CLIPBOARD_SERVICE);
            if (cm != null) {
                cm.setPrimaryClip(ClipData.newPlainText("GuiKit", text != null ? text : ""));
            }
        });
    }

    public int isNightMode() {
        Configuration cfg = getResources().getConfiguration();
        if (cfg == null) {
            return -1;
        }
        int masked = cfg.uiMode & Configuration.UI_MODE_NIGHT_MASK;
        if (masked == Configuration.UI_MODE_NIGHT_YES) {
            return 1;
        }
        if (masked == Configuration.UI_MODE_NIGHT_NO) {
            return 0;
        }
        return -1;
    }

    public boolean getDisplayMetrics(float[] outMetrics3) {
        if (outMetrics3 == null || outMetrics3.length < 3) {
            return false;
        }
        DisplayMetrics dm = getResources().getDisplayMetrics();
        if (dm == null) {
            return false;
        }
        outMetrics3[0] = dm.density;
        outMetrics3[1] = dm.xdpi;
        outMetrics3[2] = dm.ydpi;
        return true;
    }

    public boolean openDocumentDialog(
            final int requestId, final String mimeType, final boolean allowMultiple) {
        runOnUiThread(() -> {
            try {
                Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT);
                intent.addCategory(Intent.CATEGORY_OPENABLE);
                intent.setType((mimeType != null && !mimeType.isEmpty()) ? mimeType : "*/*");
                intent.putExtra(Intent.EXTRA_ALLOW_MULTIPLE, allowMultiple);
                startActivityForResult(intent, REQ_SAF_OPEN_BASE + (requestId & 0x1FFF));
            } catch (Exception e) {
                nativeOnFileDialogResult(requestId, new String[0]);
            }
        });
        return true;
    }

    public boolean createDocumentDialog(
            final int requestId, final String mimeType, final String defaultName) {
        runOnUiThread(() -> {
            try {
                Intent intent = new Intent(Intent.ACTION_CREATE_DOCUMENT);
                intent.addCategory(Intent.CATEGORY_OPENABLE);
                intent.setType((mimeType != null && !mimeType.isEmpty()) ? mimeType : "*/*");
                if (defaultName != null && !defaultName.isEmpty()) {
                    intent.putExtra(Intent.EXTRA_TITLE, defaultName);
                }
                startActivityForResult(intent, REQ_SAF_SAVE_BASE + (requestId & 0x1FFF));
            } catch (Exception e) {
                nativeOnFileDialogResult(requestId, new String[0]);
            }
        });
        return true;
    }

    public boolean openExternalUrl(final String url) {
        if (url == null || url.isEmpty()) {
            return false;
        }
        runOnUiThread(() -> {
            try {
                Intent intent = new Intent(Intent.ACTION_VIEW, Uri.parse(url));
                intent.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
                startActivity(intent);
            } catch (Exception ignored) {
            }
        });
        return true;
    }

    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        final boolean isSave = (requestCode >= REQ_SAF_SAVE_BASE);
        if (!isSave && requestCode < REQ_SAF_OPEN_BASE) {
            return;
        }
        final int requestId = isSave
                ? (requestCode - REQ_SAF_SAVE_BASE)
                : (requestCode - REQ_SAF_OPEN_BASE);

        if (resultCode != Activity.RESULT_OK || data == null) {
            nativeOnFileDialogResult(requestId, new String[0]);
            return;
        }

        ArrayList<String> resolved = new ArrayList<>();
        ClipData clip = data.getClipData();
        if (!isSave && clip != null) {
            for (int i = 0; i < clip.getItemCount(); ++i) {
                Uri uri = clip.getItemAt(i).getUri();
                String staged = stageUriToCacheFile(uri, false);
                if (staged != null && !staged.isEmpty()) {
                    resolved.add(staged);
                }
            }
        } else if (data.getData() != null) {
            String staged = stageUriToCacheFile(data.getData(), isSave);
            if (staged != null && !staged.isEmpty()) {
                resolved.add(staged);
            }
        }
        nativeOnFileDialogResult(requestId, resolved.toArray(new String[0]));
    }

    private String stageUriToCacheFile(Uri uri, boolean isSaveTarget) {
        if (uri == null) {
            return null;
        }
        String fileName = "document.bin";
        try (Cursor cursor = getContentResolver().query(uri, null, null, null, null)) {
            if (cursor != null && cursor.moveToFirst()) {
                int idx = cursor.getColumnIndex(OpenableColumns.DISPLAY_NAME);
                if (idx >= 0) {
                    String display = cursor.getString(idx);
                    if (display != null && !display.isEmpty()) {
                        fileName = display.replace('/', '_').replace('\\', '_');
                    }
                }
            }
        } catch (Exception ignored) {
        }

        if (mStagingDir == null) {
            mStagingDir = new File(getCacheDir(), "saf_staging");
        }
        //noinspection ResultOfMethodCallIgnored
        mStagingDir.mkdirs();
        File outFile = new File(mStagingDir, fileName);

        if (isSaveTarget) {
            try {
                if (!outFile.exists()) {
                    //noinspection ResultOfMethodCallIgnored
                    outFile.createNewFile();
                }
                String absPath = outFile.getAbsolutePath();
                mSaveTargetUris.put(absPath, uri);
                return absPath;
            } catch (Exception e) {
                return null;
            }
        }

        try (InputStream in = getContentResolver().openInputStream(uri)) {
            if (in != null) {
                try (FileOutputStream out = new FileOutputStream(outFile)) {
                    byte[] buf = new byte[16384];
                    int n;
                    while ((n = in.read(buf)) > 0) {
                        out.write(buf, 0, n);
                    }
                }
            }
            return outFile.getAbsolutePath();
        } catch (Exception e) {
            return uri.toString();
        }
    }

    private static final class ImeProxyView extends View {
        ImeProxyView(Context context) {
            super(context);
            setFocusable(true);
            setFocusableInTouchMode(true);
        }

        @Override
        public boolean onCheckIsTextEditor() {
            return true;
        }

        @Override
        public boolean onKeyDown(int keyCode, KeyEvent event) {
            nativeOnKeyAction(keyCode, true);
            return true;
        }

        @Override
        public boolean onKeyUp(int keyCode, KeyEvent event) {
            nativeOnKeyAction(keyCode, false);
            return true;
        }

        @Override
        public InputConnection onCreateInputConnection(EditorInfo outAttrs) {
            outAttrs.inputType =
                    InputType.TYPE_CLASS_TEXT | InputType.TYPE_TEXT_FLAG_NO_SUGGESTIONS;
            outAttrs.imeOptions = EditorInfo.IME_FLAG_NO_FULLSCREEN | EditorInfo.IME_ACTION_DONE;
            return new BaseInputConnection(this, false) {
                @Override
                public boolean commitText(CharSequence text, int newCursorPosition) {
                    if (text != null) {
                        nativeOnTextInput(text.toString());
                    }
                    return true;
                }

                @Override
                public boolean setComposingText(CharSequence text, int newCursorPosition) {
                    String s = (text != null) ? text.toString() : "";
                    int utf8Bytes = s.getBytes(StandardCharsets.UTF_8).length;
                    nativeOnTextComposition(s, utf8Bytes, 0);
                    return true;
                }

                @Override
                public boolean finishComposingText() {
                    nativeOnTextComposition("", 0, 0);
                    return true;
                }

                @Override
                public boolean performEditorAction(int actionCode) {
                    nativeOnKeyAction(KeyEvent.KEYCODE_ENTER, true);
                    nativeOnKeyAction(KeyEvent.KEYCODE_ENTER, false);
                    return true;
                }

                @Override
                public boolean deleteSurroundingText(int beforeLength, int afterLength) {
                    for (int i = 0; i < beforeLength; ++i) {
                        nativeOnKeyAction(KeyEvent.KEYCODE_DEL, true);
                        nativeOnKeyAction(KeyEvent.KEYCODE_DEL, false);
                    }
                    for (int i = 0; i < afterLength; ++i) {
                        nativeOnKeyAction(KeyEvent.KEYCODE_FORWARD_DEL, true);
                        nativeOnKeyAction(KeyEvent.KEYCODE_FORWARD_DEL, false);
                    }
                    return true;
                }

                @Override
                public boolean sendKeyEvent(KeyEvent event) {
                    if (event != null) {
                        final int action = event.getAction();
                        if (action == KeyEvent.ACTION_DOWN) {
                            nativeOnKeyAction(event.getKeyCode(), true);
                            return true;
                        } else if (action == KeyEvent.ACTION_UP) {
                            nativeOnKeyAction(event.getKeyCode(), false);
                            return true;
                        }
                    }
                    return super.sendKeyEvent(event);
                }
            };
        }
    }
}
