#pragma once
#include <random>
#include "picosha2.h"

namespace security {

	inline std::string generate_salt(size_t length = 16) {
		const std::string chars = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
		//случайное число от аппаратного шума
		std::random_device rd;
		//инициализация генератора псевдослучайных чисел Вихрь Мерсенна
		std::mt19937 gen(rd());
		//равномерное целочисленное распределение;
		// превращает громоздкие числа в числа из заданного диапазона
		std::uniform_int_distribution<size_t> dist(0, chars.size() - 1);
		std::string salt(length, '\0');
		for (size_t i = 0; i < length; i++) {
			salt[i] = chars[dist(gen)];
		}
		return salt;
	}

	inline std::string hash_password(const std::string& password) {
		std::string salt = generate_salt();
		return salt + "$" + picosha2::hash256_hex_string(salt + password);
	}

	inline bool verify_password(const std::string& password, const std::string& hash_password) {
		size_t delim = hash_password.find("$");
		if (delim == std::string::npos) {
			return false;
		}
		std::string salt = hash_password.substr(0, delim);
		std::string expected_hash = salt + '$' + picosha2::hash256_hex_string(salt + password);
		return expected_hash == hash_password;
	}
}