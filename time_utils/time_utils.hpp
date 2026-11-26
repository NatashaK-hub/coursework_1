#pragma once
#include <chrono>
#include <cstdint>
#include <format>
#include <string>

namespace time_utils {

	inline std::int64_t now_timestamp() {
		const auto now = std::chrono::system_clock::now();
		//сколько времени прошло с начала эпохи (в нс)
		const auto duration = now.time_since_epoch();
		return std::chrono::duration_cast<std::chrono::seconds>(duration).count();
	}
	inline std::string format_timestamp(int64_t ts) {
		//заворачиваем ts в std::chrono::seconds, чтобы библиотека понимала, что это секунды
		//sys_seconds - псевдоним для time_point в системных часах
		const std::chrono::sys_seconds tp{ std::chrono::seconds{ts} };
		return std::format("{:%d.%m.%Y %H:%M:%S}", tp);
	}
}