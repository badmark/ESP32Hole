#pragma once

#include <Arduino.h>
#include <IPAddress.h>
#include <Preferences.h>

enum BlockingMode : uint8_t {
    BLOCK_MODE_NULL_IP = 0,   // Respond with 0.0.0.0 (A) / :: (AAAA) / NODATA (other)
    BLOCK_MODE_NXDOMAIN = 1,  // Respond with NXDOMAIN
};

struct AppConfig {
    String wifiSsid;
    String wifiPass;
    bool useStaticIp = false;
    String staticIp = "192.168.1.53";
    String staticGw = "192.168.1.1";
    String staticMask = "255.255.255.0";
    String upstream1 = "1.1.1.1";
    String upstream2 = "9.9.9.9";
    uint8_t blockingMode = BLOCK_MODE_NULL_IP;
    bool blockingEnabled = true;

    void load() {
        Preferences prefs;
        prefs.begin("esphole", true);
        wifiSsid = prefs.getString("ssid", "");
        wifiPass = prefs.getString("pass", "");
        useStaticIp = prefs.getBool("static_en", false);
        staticIp = prefs.getString("static_ip", "192.168.1.53");
        staticGw = prefs.getString("static_gw", "192.168.1.1");
        staticMask = prefs.getString("static_mk", "255.255.255.0");
        upstream1 = prefs.getString("up1", "1.1.1.1");
        upstream2 = prefs.getString("up2", "9.9.9.9");
        blockingMode = prefs.getUChar("bmode", BLOCK_MODE_NULL_IP);
        blockingEnabled = prefs.getBool("ben", true);
        prefs.end();
    }

    void save() const {
        Preferences prefs;
        prefs.begin("esphole", false);
        prefs.putString("ssid", wifiSsid);
        prefs.putString("pass", wifiPass);
        prefs.putBool("static_en", useStaticIp);
        prefs.putString("static_ip", staticIp);
        prefs.putString("static_gw", staticGw);
        prefs.putString("static_mk", staticMask);
        prefs.putString("up1", upstream1);
        prefs.putString("up2", upstream2);
        prefs.putUChar("bmode", blockingMode);
        prefs.putBool("ben", blockingEnabled);
        prefs.end();
    }
};

extern AppConfig gConfig;
extern volatile uint32_t gPauseUntilMs;
extern volatile bool gApMode;
