package com.bwport.app;

import android.content.ContentResolver;
import android.content.ContentUris;
import android.content.ContentValues;
import android.content.Context;
import android.database.Cursor;
import android.net.Uri;
import android.os.Build;
import android.os.Environment;
import android.provider.MediaStore;
import android.util.Log;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.io.OutputStream;

/**
 * A copy of log.txt in the public Downloads folder: Download/bwport/log.txt, so that `adb pull /sdcard/Download/bwport/log.txt` and
 * Firebase Test Lab's --directories-to-pull /sdcard/Download/bwport work on Android 11+ without root. The app's own files
 * (/sdcard/Android/data/com.bwport.app/files/log.txt, which stays) are not readable by adb or Test Lab there (scoped storage:
 * Pixel 5, Android 11, round px5a). Android 10+ goes through MediaStore.Downloads (no permission needed for a file the app made),
 * Android 9 and older write the folder directly (WRITE_EXTERNAL_STORAGE, manifest maxSdkVersion 28).
 * The game process (BwportActivity) copies every few seconds while the file changes, at pause/stop/destroy and when a Test Lab
 * game loop finishes. A file left by an earlier install belongs to that install: MediaStore then names ours "log (1).txt".
 */
final class LogExport {
    private static final String TAG = "bwport";
    private static final String DIR = "bwport";
    private static final String NAME = "log.txt";
    private static final long EVERY_MS = 5000, EARLY_MS = 1000, EARLY_S = 60;   // every second for a minute (an early crash kills the process)
    private static long lastLen = -1, lastTime = -1;
    private static Thread thread;

    private LogExport() {
    }

    /** Starts the periodic copy (once per process). */
    static synchronized void start(final Context ctx) {
        if (thread != null) {
            return;
        }
        final Context app = ctx.getApplicationContext();
        thread = new Thread(new Runnable() {
            @Override
            public void run() {
                long t0 = System.nanoTime();
                for (;;) {
                    copy(app);
                    try {
                        Thread.sleep((System.nanoTime() - t0) / 1000000000L < EARLY_S ? EARLY_MS : EVERY_MS);
                    } catch (InterruptedException e) {
                        return;
                    }
                }
            }
        }, "bwport-logexport");
        thread.setDaemon(true);
        thread.start();
    }

    /** Copies log.txt now (a no-op when it has not changed since the last copy). Never throws. */
    static synchronized void copy(Context ctx) {
        try {
            File src = new File(ctx.getExternalFilesDir(null), "log.txt");
            if (!src.isFile() || (src.length() == lastLen && src.lastModified() == lastTime)) {
                return;
            }
            long len = src.length(), time = src.lastModified();
            if (Build.VERSION.SDK_INT >= 29) {
                copyMediaStore(ctx, src);
            } else {
                File d = new File(Environment.getExternalStoragePublicDirectory(Environment.DIRECTORY_DOWNLOADS), DIR);
                d.mkdirs();
                try (InputStream in = new FileInputStream(src); OutputStream o = new FileOutputStream(new File(d, NAME))) {
                    pump(in, o);
                }
            }
            lastLen = len;
            lastTime = time;
        } catch (Exception e) {
            Log.w(TAG, "log export: " + e);
        }
    }

    private static void copyMediaStore(Context ctx, File src) throws java.io.IOException {
        ContentResolver r = ctx.getContentResolver();
        Uri coll = MediaStore.Downloads.EXTERNAL_CONTENT_URI, dst = null;
        // our earlier copy (RELATIVE_PATH has a trailing slash; only the app's own files are visible to it)
        try (Cursor c = r.query(coll, new String[] {MediaStore.MediaColumns._ID},
                MediaStore.MediaColumns.RELATIVE_PATH + "=? AND " + MediaStore.MediaColumns.DISPLAY_NAME + "=?",
                new String[] {Environment.DIRECTORY_DOWNLOADS + "/" + DIR + "/", NAME}, null)) {
            if (c != null && c.moveToFirst()) {
                dst = ContentUris.withAppendedId(coll, c.getLong(0));
            }
        }
        if (dst == null) {
            ContentValues v = new ContentValues();
            v.put(MediaStore.MediaColumns.DISPLAY_NAME, NAME);
            v.put(MediaStore.MediaColumns.MIME_TYPE, "text/plain");
            v.put(MediaStore.MediaColumns.RELATIVE_PATH, Environment.DIRECTORY_DOWNLOADS + "/" + DIR);
            dst = r.insert(coll, v);
            if (dst == null) {
                throw new java.io.IOException("MediaStore insert failed");
            }
        }
        try (InputStream in = new FileInputStream(src); OutputStream o = r.openOutputStream(dst, "wt")) {
            if (o == null) {
                throw new java.io.IOException("no stream for " + dst);
            }
            pump(in, o);
        }
    }

    private static void pump(InputStream in, OutputStream o) throws java.io.IOException {
        byte[] b = new byte[65536];
        for (int n; (n = in.read(b)) > 0;) {
            o.write(b, 0, n);
        }
    }
}
