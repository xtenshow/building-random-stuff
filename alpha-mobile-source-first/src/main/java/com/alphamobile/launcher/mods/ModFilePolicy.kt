package com.alphamobile.launcher.mods

import android.content.Context
import java.io.File
import java.util.Locale

/**
 * Central policy for launcher file verification and cleanup.
 *
 * A file missing from a remote manifest is NOT sufficient reason to delete it.
 * The caller must pass launcherManaged=true only for files installed/owned
 * by the launcher. This policy intentionally fails closed.
 */
object ModFilePolicy {
    private const val PREFS_NAME = "alpha_launcher_file_policy"

    const val KEY_DISABLE_OPTIONAL_FILE_CHECK = "disable_optional_file_check"
    const val KEY_PRESERVE_USER_MODS = "preserve_user_mods"

    private val protectedDirectoryNames = setOf(
        "mods", "modloader", "monetloader", "moonloader", "cleo", "scripts"
    )

    private val protectedExtensions = setOf(
        ".asi", ".lua", ".luac", ".cs", ".csa"
    )

    fun optionalFileCheckDisabled(context: Context): Boolean =
        context.getSharedPreferences(PREFS_NAME, Context.MODE_PRIVATE)
            .getBoolean(KEY_DISABLE_OPTIONAL_FILE_CHECK, false)

    fun preserveUserMods(context: Context): Boolean =
        context.getSharedPreferences(PREFS_NAME, Context.MODE_PRIVATE)
            .getBoolean(KEY_PRESERVE_USER_MODS, true)

    /** Skip optional manifest scan/cleanup, but not required-file repair. */
    fun shouldRunOptionalFileCheck(context: Context): Boolean =
        !optionalFileCheckDisabled(context)

    /** Detect common SA-MP / MonetLoader user content. */
    fun isUserModFile(candidate: File, gameRoot: File? = null): Boolean {
        val canonicalCandidate = runCatching { candidate.canonicalFile }
            .getOrElse { candidate.absoluteFile }
        val absolute = canonicalCandidate.path
            .replace('\\', '/').lowercase(Locale.ROOT)

        val relative = gameRoot?.let { root ->
            val canonicalRoot = runCatching { root.canonicalFile }
                .getOrElse { root.absoluteFile }
            val rootPath = canonicalRoot.path
                .replace('\\', '/').trimEnd('/')
            if (absolute.startsWith(rootPath + "/")) {
                absolute.removePrefix(rootPath + "/")
            } else {
                absolute
            }
        } ?: absolute

        val segments = relative.split('/').filter { it.isNotBlank() }
        if (segments.any { it in protectedDirectoryNames }) return true

        if (segments.any { it == "com.alphamobile.game" } &&
            segments.any { it == "android" } &&
            segments.any { it == "media" } &&
            segments.any { it == "monetloader" }) return true

        val filename = segments.lastOrNull().orEmpty()
        return protectedExtensions.any { filename.endsWith(it) }
    }

    /**
     * Delete only files explicitly marked launcher-owned. Unknown/unlisted
     * files and user mods are preserved by default.
     */
    fun mayDeleteFile(
        context: Context,
        candidate: File,
        gameRoot: File,
        launcherManaged: Boolean
    ): Boolean {
        if (optionalFileCheckDisabled(context)) return false
        if (!launcherManaged) return false
        if (preserveUserMods(context) && isUserModFile(candidate, gameRoot)) return false
        return true
    }
}
