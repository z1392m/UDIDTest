package com.example.offlineqa;

/** Synthetic test fixture provider, not a device identity API. */
public final class TestIdProvider {
    static {
        System.loadLibrary("patcher");
    }
    private TestIdProvider() {}
    public static native String generate();
}
