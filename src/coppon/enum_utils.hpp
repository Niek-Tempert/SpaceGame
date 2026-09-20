#pragma once

#include <common/types.h>

#define ENUM_CLASS_FLAGS(TEnum) \
	constexpr inline TEnum& operator|=(TEnum& a, TEnum b) { return a = (TEnum)(std::underlying_type_t<TEnum>(a) | std::underlying_type_t<TEnum>(b)); } \
	constexpr inline TEnum& operator&=(TEnum& a, TEnum b) { return a = (TEnum)(std::underlying_type_t<TEnum>(a) & std::underlying_type_t<TEnum>(b)); } \
	constexpr inline TEnum& operator^=(TEnum& a, TEnum b) { return a = (TEnum)(std::underlying_type_t<TEnum>(a) ^ std::underlying_type_t<TEnum>(b)); } \
	constexpr inline TEnum  operator| (TEnum  a, TEnum b) { return (TEnum)(std::underlying_type_t<TEnum>(a) | std::underlying_type_t<TEnum>(b)); } \
	constexpr inline TEnum  operator& (TEnum  a, TEnum b) { return (TEnum)(std::underlying_type_t<TEnum>(a) & std::underlying_type_t<TEnum>(b)); } \
	constexpr inline TEnum  operator^ (TEnum  a, TEnum b) { return (TEnum)(std::underlying_type_t<TEnum>(a) ^ std::underlying_type_t<TEnum>(b)); } \
	constexpr inline TEnum  operator! (TEnum  a) { return (TEnum)!std::underlying_type_t<TEnum>(a); } \
	constexpr inline TEnum  operator~ (TEnum  a) { return (TEnum)~std::underlying_type_t<TEnum>(a); }

template<typename TEnum>
inline bool hasFlag(TEnum flags, TEnum contains) {
	return (std::underlying_type_t<TEnum>(flags) & std::underlying_type_t<TEnum>(contains)) == std::underlying_type_t<TEnum>(contains);
}

template<typename TEnum>
inline bool hasAnyFlag(TEnum flags, TEnum contains) {
	return (std::underlying_type_t<TEnum>(flags) & std::underlying_type_t<TEnum>(contains)) != 0;
}
