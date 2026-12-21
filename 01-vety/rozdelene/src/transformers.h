#pragma once

#include <concepts>

// pozadavek na transformujici tridu: jde vytvorit bez parametru a zavolat jako char -> char
template<typename T>
concept Char_Transformer = std::default_initializable<T> && requires(const T t, char c) {
	{ t(c) } -> std::same_as<char>;
};

// prevede znaky a-z na velka pismena
struct UpperCaseTransformer {
	char operator()(char c) const {
		return (c >= 'a' && c <= 'z') ? static_cast<char>(c - 'a' + 'A') : c;
	}
};

// posune znaky a-z, A-Z v abecede o 1 (z -> a, Z -> A), ostatni necha byt
struct AlphabetShiftTransformer {
	char operator()(char c) const {
		if (c >= 'a' && c <= 'z') {
			return static_cast<char>('a' + (c - 'a' + 1) % 26);
		}
		if (c >= 'A' && c <= 'Z') {
			return static_cast<char>('A' + (c - 'A' + 1) % 26);
		}
		return c;
	}
};
