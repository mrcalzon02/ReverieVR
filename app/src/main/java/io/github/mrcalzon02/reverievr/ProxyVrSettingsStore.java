package io.github.mrcalzon02.reverievr;

import android.content.Context;
import android.content.SharedPreferences;

/** Independent local Android store, one atomic record for each settings change. */
final class ProxyVrSettingsStore {
    private static final String FILE = "reverie_proxyvr_settings";
    private static final String KEY = "projection_v1";
    private final SharedPreferences prefs;
    ProxyVrSettingsStore(Context context) {
        prefs = context.getSharedPreferences(FILE, Context.MODE_PRIVATE);
    }
    ProxyVrSettings load() {
        try { return ProxyVrSettings.decode(prefs.getString(KEY, null)); }
        catch (ClassCastException ex) { return ProxyVrSettings.defaults(); }
    }
    boolean save(ProxyVrSettings settings) { return prefs.edit().putString(KEY, settings.encode()).commit(); }
    void reset() { prefs.edit().remove(KEY).apply(); }
}
