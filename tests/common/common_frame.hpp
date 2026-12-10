/************************************************************************
 * Copyright (c) 2026 Alvaro Cabrera Barrio
 * This code is licensed under MIT license (see LICENSE.txt for details)
 ************************************************************************/
/**
 * @file common_frame.hpp
 * @date 23/09/2026
 * @brief Short description
 *
 * Longer description
 */

#pragma once

// --- Includes ---
#include "common_structs.hpp"

#include <rbe/frames.hpp>


// ============================================================
// Test headers
// ============================================================

// clang-format off
struct [[=rbe::little, =rbe::pack]] PlainHeader {
  std::uint16_t type;
  std::uint16_t sequence;
};

struct [[=rbe::little, =rbe::pack]] FrameLengthHeader {
  std::uint8_t type;
  [[=rbe::frame_length]] std::uint16_t length;
};

struct [[=rbe::little, =rbe::pack]] PayloadLengthHeader {
  [[=rbe::payload_length]] std::uint16_t length;
};

struct [[=rbe::little, =rbe::pack]] HeaderLengthHeader {
  [[=rbe::header_length]] std::uint8_t length;
  std::uint8_t flags;
};

struct [[=rbe::little, = rbe::pack]] MessageIdHeader {
  [[=rbe::id]] std::int32_t id;
};

struct [[=rbe::big, =rbe::pack]] HeaderWithCount {
  [[=rbe::payload_count]] std::uint16_t count;
  std::uint16_t flags;
};

// clang-format on

// ============================================================
// Shorthands
// ============================================================
using candidates = rbe::frames::any<MessageWithHeader, MessageWithHeaderPack>;
using msg_frame  = rbe::frames::frame<CommonHeader, MessageWithHeader>; // one wirable payload
using any_frame  = rbe::frames::frame<CommonHeader, candidates>; // candidate set payload
using blob_frame = rbe::frames::frame<CommonHeader, rbe::frames::blob>; // opaque bytes payload
using nested     = rbe::frames::frame<NestedPackParent, msg_frame>; // nested frame payload
using packet     = rbe::frames::frame<NestedPackParent, rbe::frames::many<any_frame>>; // two-level protocol

struct[[= rbe::id(0)]] msg_1 {
  int value1;
  constexpr auto operator==(msg_1 const&) const -> bool = default;
};

struct[[= rbe::id(1)]] msg_2 {
  std::array<int, 25> numbers;
  constexpr auto operator==(msg_2 const&) const -> bool = default;
};

struct[[= rbe::id(2)]] msg_3 {
  char type;
  constexpr auto operator==(msg_3 const&) const -> bool = default;
};

struct[[ = rbe::id(42), = rbe::empty ]] heartbeat {
  constexpr auto operator==(heartbeat const&) const -> bool = default;
};

// The SBE shape: one header carrying both the id that selects the message and the extent of the
// message block, so a sender on a newer schema can declare a block longer than this build knows how
// to decode.
struct[[ = rbe::little, = rbe::pack ]] IdAndBlockLengthHeader {
  [[= rbe::payload_length]] std::uint16_t block_length;
  [[= rbe::id]] std::int32_t template_id;
};

template<typename T>
concept msgs_1_and_2 = std::same_as<T, msg_1> or std::same_as<T, msg_2>;


// A type that is not wirable (it holds a view, not the bytes) but whose size is extractable at runtime: it is built
// from a span of bytes and reports its own size, here a one-byte length prefix followed by that many bytes.
struct[[= rbe::id(8)]] msg_nonwirable {
  std::span<std::byte const> bytes;

  constexpr explicit msg_nonwirable(std::span<std::byte const> data) : bytes(data) { }

  [[nodiscard]] constexpr auto size() const -> std::size_t { return bytes.size(); }
};
namespace dsrl {

using any_test                 = rbe::frames::dsrl::any<msg_1, msg_2, msg_3>;
using any_test_with_heartbeat  = rbe::frames::dsrl::any<msg_1, msg_2, msg_3, heartbeat>;
using any_test_with_heartbeat  = rbe::frames::dsrl::any<msg_1, msg_2, msg_3, heartbeat>;
using any_test_with_nonwirable = rbe::frames::dsrl::any<msg_1, msg_2, msg_nonwirable>;

} // namespace dsrl
