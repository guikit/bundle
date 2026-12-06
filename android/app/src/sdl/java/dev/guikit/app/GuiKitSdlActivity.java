package dev.guikit.app;

import android.graphics.Insets;
import android.os.Build;
import android.os.Bundle;
import android.util.DisplayMetrics;
import android.view.View;
import android.view.Window;
import android.view.WindowInsets;
import android.view.WindowManager;

import org.libsdl.app.SDLActivity;

/**
 * SDL3 Android Activity entry point for {@code guikit_showroom_sdl}.
 * Loads the statically linked {@code libguikit_showroom_sdl.so} library and reports
 * live software keyboard (IME) occlusion height in pixels to {@code SdlPlatformWindow}.
 */
public class GuiKitSdlActivity extends SDLActivity {

    private static native void nativeOnImeHeightChanged(int imeBottomPx);

    @Override
    protected String[] getLibraries() {
        return new String[] {"guikit_showroom_sdl"};
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        Window window = getWindow();
        if (window != null && Build.VERSION.SDK_INT >= Build.VERSION_CODES.P) {
            WindowManager.LayoutParams lp = window.getAttributes();
            lp.layoutInDisplayCutoutMode =
                    WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
            window.setAttributes(lp);
        }
        super.onCreate(savedInstanceState);

        if (window != null) {
            View decor = window.getDecorView();
            decor.setOnApplyWindowInsetsListener((v, insets) -> {
                int imePx = 0;
                if (insets != null) {
                    if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
                        Insets ime = insets.getInsets(WindowInsets.Type.ime());
                        imePx = ime.bottom;
                    } else {
                        int sysBottom = insets.getSystemWindowInsetBottom();
                        DisplayMetrics dm = getResources().getDisplayMetrics();
                        if (dm != null && sysBottom > dm.heightPixels / 5) {
                            imePx = sysBottom;
                        }
                    }
                }
                try {
                    nativeOnImeHeightChanged(imePx);
                } catch (UnsatisfiedLinkError ignored) {
                }
                return v.onApplyWindowInsets(insets);
            });
        }
    }
}
