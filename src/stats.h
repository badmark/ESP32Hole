#pragma once

#include <Arduino.h>
#include <stdint.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#include "blocklist.h"

struct QueryLogEntry {
    uint32_t uptimeSec;
    uint32_t clientIp;   // network byte order
    uint16_t qtype;
    uint8_t decision;    // BlockDecision
    char domain[80];
};

struct DomainCount {
    char domain[80];
    uint32_t count;
};

struct ClientCount {
    uint32_t clientIp;
    uint32_t count;
    uint32_t blocked;
};

class StatsManager {
public:
    static constexpr size_t LOG_CAPACITY = 80;
    static constexpr size_t TOP_DOMAINS_CAP = 48;
    static constexpr size_t TOP_CLIENTS_CAP = 24;

    void begin();
    void recordQuery(uint32_t clientIp, const char* domain, uint16_t qtype, BlockDecision decision);
    void recordTimeout();
    void reset();

    String buildStatsJson() const;
    String buildQueriesJson() const;

    uint32_t totalQueries() const { return _totalQueries; }
    uint32_t blockedQueries() const { return _blockedQueries; }
    uint32_t forwardedQueries() const { return _forwardedQueries; }
    uint32_t upstreamTimeouts() const { return _upstreamTimeouts; }

    static const char* qtypeName(uint16_t qtype);
    static const char* decisionName(uint8_t d);
    static String ipToString(uint32_t netOrderIp);
    static String jsonEscape(const char* s);

private:
    mutable SemaphoreHandle_t _mutex = nullptr;
    uint32_t _totalQueries = 0;
    uint32_t _blockedQueries = 0;
    uint32_t _forwardedQueries = 0;
    uint32_t _upstreamTimeouts = 0;

    QueryLogEntry _log[LOG_CAPACITY]{};
    size_t _logHead = 0;
    size_t _logCount = 0;

    DomainCount _topBlocked[TOP_DOMAINS_CAP]{};
    ClientCount _topClients[TOP_CLIENTS_CAP]{};
};

extern StatsManager gStats;
