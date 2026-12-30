#pragma once

#include <WiFi.h>
#include <time.h>
#include <Timber.h>
#include "wifi_config.h"

/*
 * Connects to the WiFi network in wifi_config.h and syncs the clock over NTP.
 * A successful NTP sync shows that the device has internet access.
 * Non-blocking: call wifiLoop() from loop().
 */

#define WIFI_RETRY_MS 10000
#define WIFI_NTP_SERVER "pool.ntp.org"

static bool wifi_enabled = false;
static bool wifi_time_synced = false;
static bool wifi_ntp_started = false;
static uint32_t wifi_last_attempt = 0;

static inline void wifiStart()
{
  if (strlen(WIFI_SSID) == 0)
    return; // WiFi not configured

  wifi_enabled = true;
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  wifi_last_attempt = millis();
  Timber.i("WiFi: connecting to %s", WIFI_SSID);
}

static inline void wifiLoop()
{
  if (!wifi_enabled)
    return;

  if (WiFi.status() != WL_CONNECTED)
  {
    wifi_time_synced = false;
    wifi_ntp_started = false;
    if (millis() - wifi_last_attempt >= WIFI_RETRY_MS)
    {
      wifi_last_attempt = millis();
      WiFi.reconnect();
    }
    return;
  }

  if (!wifi_ntp_started)
  {
    // Start SNTP once per connection, then poll for the result
    configTzTime("UTC0", WIFI_NTP_SERVER);
    wifi_ntp_started = true;
  }

  if (!wifi_time_synced)
  {
    struct tm info;
    if (getLocalTime(&info, 0))
    {
      wifi_time_synced = true;
      Timber.i("WiFi: IP %s, internet reachable (NTP ok)", WiFi.localIP().toString().c_str());
    }
  }
}
