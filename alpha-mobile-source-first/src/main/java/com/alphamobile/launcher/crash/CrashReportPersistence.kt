package com.alphamobile.launcher.crash

import android.content.Context
import android.os.Build
import android.util.Log
import java.io.File
import java.io.FileWriter
import java.text.SimpleDateFormat
import java.util.Date
import java.util.Locale
import java.util.concurrent.atomic.AtomicBoolean

/**
 * Durable fallback for uncaught Java/Kotlin exceptions.
 * Delegates to the previously installed handler so AlphaLogcat/Crashlytics
 * remain active. Native crashes are not reliably catchable by this handler.
 */
object CrashReportPersistence {
    private const val TAG = "AlphaCrashPersist"
    private val installed = AtomicBoolean(false)

    @Volatile private var reportFile: File? = null

    @JvmStatic
    fun install(context: Context) {
        if (!installed.compareAndSet(false, true)) return

        val appContext = context.applicationContext
        val directory = File(appContext.filesDir, "crash-reports")
        if (!directory.exists() && !directory.mkdirs()) {
            Log.e(TAG, "Could not create crash report directory: ${directory.absolutePath}")
        }
        reportFile = File(directory, "last_crash_report.txt")

        val previous = Thread.getDefaultUncaughtExceptionHandler()
        Thread.setDefaultUncaughtExceptionHandler { thread, error ->
            runCatching { persist(appContext, thread, error) }
                .onFailure { Log.e(TAG, "Failed to persist crash report", it) }
            try {
                previous?.uncaughtException(thread, error)
            } catch (handlerError: Throwable) {
                Log.e(TAG, "Previous crash handler failed", handlerError)
            }
        }
    }

    @JvmStatic
    fun getReportFile(context: Context): File =
        reportFile ?: File(context.filesDir, "crash-reports/last_crash_report.txt")

    private fun persist(context: Context, thread: Thread, error: Throwable) {
        val target = getReportFile(context)
        target.parentFile?.let { if (!it.exists()) it.mkdirs() }

        val timestamp = SimpleDateFormat(
            "yyyy-MM-dd HH:mm:ss.SSS Z", Locale.US
        ).format(Date())

        val version = runCatching {
            val info = context.packageManager.getPackageInfo(context.packageName, 0)
            @Suppress("DEPRECATION")
            val versionCode = if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.P) {
                info.longVersionCode
            } else {
                info.versionCode.toLong()
            }
            "${info.versionName ?: "unknown"} ($versionCode)"
        }.getOrDefault("unknown")

        FileWriter(target, false).use { writer ->
            writer.appendLine("Alpha Mobile crash report")
            writer.appendLine("Time: $timestamp")
            writer.appendLine("Package: ${context.packageName}")
            writer.appendLine("Version: $version")
            writer.appendLine("Device: ${Build.MANUFACTURER} ${Build.MODEL}")
            writer.appendLine("Android: ${Build.VERSION.RELEASE} (API ${Build.VERSION.SDK_INT})")
            writer.appendLine("Thread: ${thread.name} (${thread.id})")
            writer.appendLine()
            writer.append(Log.getStackTraceString(error))
            writer.appendLine()
        }
    }
}
