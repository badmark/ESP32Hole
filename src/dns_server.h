#pragma once

#include <Arduino.h>
#include <stdint.h>

class DnsBlackholeServer {
public:
    bool begin();
    void updateUpstreams(const String& up1, const String& up2);

private:
    static void taskEntry(void* arg);
    void runLoop();

    void handleClientPacket(uint8_t* buf, int len, const struct sockaddr_in& clientAddr);
    void handleUpstreamPacket(uint8_t* buf, int len);
    void checkTimeouts();

    int buildReplyHeaderAndQuestion(const uint8_t* req, int questionEnd, uint8_t* resp, uint8_t rcode, uint16_t ancount);
    void sendIpReply(const uint8_t* req, int questionEnd, uint16_t qtype, const uint8_t* ipBytes, int ipLen,
                     uint32_t ttl, const struct sockaddr_in& clientAddr);
    void sendEmptyReply(const uint8_t* req, int questionEnd, uint8_t rcode, const struct sockaddr_in& clientAddr);

    int _listenSock = -1;
    int _upstreamSock = -1;
    volatile uint32_t _upstream1Ip = 0;  // network byte order
    volatile uint32_t _upstream2Ip = 0;  // network byte order
    uint16_t _nextTxId = 1;
};

extern DnsBlackholeServer gDnsServer;
