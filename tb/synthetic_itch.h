#pragma once
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

struct MoldPacket {
    uint64_t seq;
    uint16_t msg_count;
    std::vector<uint8_t> wire_bytes;
};

inline void push_be16(std::vector<uint8_t>& buf, uint16_t v) {
    buf.push_back(static_cast<uint8_t>((v >> 8) & 0xFF));
    buf.push_back(static_cast<uint8_t>(v & 0xFF));
}

inline void push_be32(std::vector<uint8_t>& buf, uint32_t v) {
    for (int i = 3; i >= 0; --i) {
        buf.push_back(static_cast<uint8_t>((v >> (i * 8)) & 0xFF));
    }
}

inline void push_be48(std::vector<uint8_t>& buf, uint64_t v) {
    for (int i = 5; i >= 0; --i) {
        buf.push_back(static_cast<uint8_t>((v >> (i * 8)) & 0xFF));
    }
}

inline void push_be64(std::vector<uint8_t>& buf, uint64_t v) {
    for (int i = 7; i >= 0; --i) {
        buf.push_back(static_cast<uint8_t>((v >> (i * 8)) & 0xFF));
    }
}

inline void push_stock8(std::vector<uint8_t>& buf, const char* sym) {
    for (int i = 0; i < 8; ++i) {
        char c = (sym && sym[i]) ? sym[i] : ' ';
        buf.push_back(static_cast<uint8_t>(c));
    }
}

// 1. Add Order No MPID ('A', 36 bytes)
inline std::vector<uint8_t> make_itch_add(
    uint16_t locate, uint16_t tracking, uint64_t ts,
    uint64_t order_ref, char side, uint32_t shares,
    const char* stock, uint32_t price) {
    std::vector<uint8_t> m;
    m.reserve(36);
    m.push_back('A');
    push_be16(m, locate);
    push_be16(m, tracking);
    push_be48(m, ts);
    push_be64(m, order_ref);
    m.push_back(static_cast<uint8_t>(side));
    push_be32(m, shares);
    push_stock8(m, stock);
    push_be32(m, price);
    return m;
}

// 2. Order Executed ('E', 31 bytes)
inline std::vector<uint8_t> make_itch_exec(
    uint16_t locate, uint16_t tracking, uint64_t ts,
    uint64_t order_ref, uint32_t exec_shares, uint64_t match_num) {
    std::vector<uint8_t> m;
    m.reserve(31);
    m.push_back('E');
    push_be16(m, locate);
    push_be16(m, tracking);
    push_be48(m, ts);
    push_be64(m, order_ref);
    push_be32(m, exec_shares);
    push_be64(m, match_num);
    return m;
}

// 3. Order Cancel ('X', 23 bytes)
inline std::vector<uint8_t> make_itch_cancel(
    uint16_t locate, uint16_t tracking, uint64_t ts,
    uint64_t order_ref, uint32_t cxl_shares) {
    std::vector<uint8_t> m;
    m.reserve(23);
    m.push_back('X');
    push_be16(m, locate);
    push_be16(m, tracking);
    push_be48(m, ts);
    push_be64(m, order_ref);
    push_be32(m, cxl_shares);
    return m;
}

// 4. Order Delete ('D', 19 bytes)
inline std::vector<uint8_t> make_itch_delete(
    uint16_t locate, uint16_t tracking, uint64_t ts, uint64_t order_ref) {
    std::vector<uint8_t> m;
    m.reserve(19);
    m.push_back('D');
    push_be16(m, locate);
    push_be16(m, tracking);
    push_be48(m, ts);
    push_be64(m, order_ref);
    return m;
}

// 5. Order Replace ('U', 35 bytes)
inline std::vector<uint8_t> make_itch_replace(
    uint16_t locate, uint16_t tracking, uint64_t ts,
    uint64_t orig_ref, uint64_t new_ref, uint32_t shares, uint32_t price) {
    std::vector<uint8_t> m;
    m.reserve(35);
    m.push_back('U');
    push_be16(m, locate);
    push_be16(m, tracking);
    push_be48(m, ts);
    push_be64(m, orig_ref);
    push_be64(m, new_ref);
    push_be32(m, shares);
    push_be32(m, price);
    return m;
}

// 6. Trade Non-Cross ('P', 44 bytes)
inline std::vector<uint8_t> make_itch_trade(
    uint16_t locate, uint16_t tracking, uint64_t ts,
    uint64_t order_ref, char side, uint32_t shares,
    const char* stock, uint32_t price, uint64_t match_num) {
    std::vector<uint8_t> m;
    m.reserve(44);
    m.push_back('P');
    push_be16(m, locate);
    push_be16(m, tracking);
    push_be48(m, ts);
    push_be64(m, order_ref);
    m.push_back(static_cast<uint8_t>(side));
    push_be32(m, shares);
    push_stock8(m, stock);
    push_be32(m, price);
    push_be64(m, match_num);
    return m;
}

// 7. Synthetic malformed message (unknown type or wrong byte count)
inline std::vector<uint8_t> make_itch_malformed(uint8_t bad_type, size_t total_len) {
    std::vector<uint8_t> m(total_len, 0x11);
    if (!m.empty()) m[0] = bad_type;
    return m;
}

// Wrap 0..N ITCH messages into a MoldUDP64 packet (0 messages = heartbeat)
inline MoldPacket build_mold_packet(
    uint64_t seq,
    const std::vector<std::vector<uint8_t>>& msgs,
    const char* session = "SYNTHSESS1") {
    MoldPacket pkt;
    pkt.seq = seq;
    pkt.msg_count = static_cast<uint16_t>(msgs.size());

    for (int i = 0; i < 10; ++i) {
        char c = (session && session[i]) ? session[i] : ' ';
        pkt.wire_bytes.push_back(static_cast<uint8_t>(c));
    }
    push_be64(pkt.wire_bytes, pkt.seq);
    push_be16(pkt.wire_bytes, pkt.msg_count);

    for (const auto& m : msgs) {
        push_be16(pkt.wire_bytes, static_cast<uint16_t>(m.size()));
        pkt.wire_bytes.insert(pkt.wire_bytes.end(), m.begin(), m.end());
    }
    return pkt;
}
