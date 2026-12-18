#pragma once

#include <Arduino.h>

class WebDashboardServer {
public:
    void begin();
    void handleClient();
};

extern WebDashboardServer gWebServer;
