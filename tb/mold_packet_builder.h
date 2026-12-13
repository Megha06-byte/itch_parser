#pragma once
#include <cstdint>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

struct MoldPacket {
    uint64_t seq;
    uint16_t msg_count;
    std::vector<uint8_t> wire_bytes; // 20B header + [2B len + ITCH payload] * msg_count
};

inline void push_be16(std::vector<uint8_t>& out, uint16_t v) {
    out.push_back(static_cast<uint8_t>((v >> 8) & 0xFF));
    out.push_back(static_cast<uint8_t>(v & 0xFF));
}

inline void push_be64(std::vector<uint8_t>& out, uint64_t v) {
    for (int i = 7; i >= 0; --i) {
        out.push_back(static_cast<uint8_t>((v >> (i * 8)) & 0xFF));
    }
}

// Wraps 1 or more raw ITCH messages into a MoldUDP64 packet
inline MoldPacket build_mold_packet(uint64_t seq, const std::vector<std::vector<uint8_t>>& msgs) {
    MoldPacket pkt;
    pkt.seq = seq;
    pkt.msg_count = static_cast<uint16_t>(msgs.size());

    // 10-byte session placeholder + 8-byte seq + 2-byte msg_count = 20 bytes
    for (int i = 0; i < 10; ++i) pkt.wire_bytes.push_back(0x00);
    push_be64(pkt.wire_bytes, pkt.seq);
    push_be16(pkt.wire_bytes, pkt.msg_count);

    for (const auto& m : msgs) {
        push_be16(pkt.wire_bytes, static_cast<uint16_t>(m.size()));
        pkt.wire_bytes.insert(pkt.wire_bytes.end(), m.begin(), m.end());
    }
    return pkt;
}

// Parses hex lines (one ITCH message per non-empty line)
inline std::vector<std::vector<uint8_t>> load_itch_hex_lines(const std::string& path) {
    std::vector<std::vector<uint8_t>> msgs;
    std::ifstream ifs(path);
    std::string line;
    while (std::getline(ifs, line)) {
        std::string hex;
        for (char c : line) {
            if (!std::isspace(static_cast<unsigned char>(c))) hex.push_back(c);
        }
        if (hex.size() < 2 || (hex.size() % 2) != 0) continue;
        std::vector<uint8_t> bytes;
        bytes.reserve(hex.size() / 2);
        for (size_t i = 0; i < hex.size(); i += 2) {
            uint8_t b = static_cast<uint8_t>(std::strtoul(hex.substr(i, 2).c_str(), nullptr, 16));
            bytes.push_back(b);
        }
        msgs.push_back(std::move(bytes));
    }
    return msgs;
}