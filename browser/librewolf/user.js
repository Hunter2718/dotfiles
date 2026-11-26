// LibreWolf - Privacy-first daily driver
// Build on LibreWolf's maintained privacy defaults.

// CUSTOMIZATION
user_pref("toolkit.legacyUserProfileCustomizations.stylesheets", true);

// FINGERPRINTING
user_pref("privacy.resistFingerprinting", true);
user_pref("privacy.resistFingerprinting.letterboxing", true);

// SECURITY
user_pref("librewolf.jit.enabled-by-default", false);
user_pref("dom.security.https_only_mode", true);

// CONTAINERS
user_pref("privacy.userContext.enabled", true);
user_pref("privacy.userContext.ui.enabled", true);

// SEARCH PRIVACY
user_pref("browser.search.suggest.enabled", false);
user_pref("browser.urlbar.suggest.searches", false);

// SHUTDOWN PRIVACY
user_pref("privacy.sanitize.sanitizeOnShutdown", true);
user_pref("privacy.clearOnShutdown_v2.cookiesAndStorage", true);
user_pref("privacy.clearOnShutdown_v2.cache", true);
user_pref("privacy.clearOnShutdown_v2.browsingHistoryAndDownloads", true);
user_pref("privacy.clearOnShutdown_v2.formdata", true);
user_pref("privacy.clearOnShutdown_v2.siteSettings", false);
