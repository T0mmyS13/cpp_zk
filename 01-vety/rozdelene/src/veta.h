#pragma once

#include <cstddef>
#include <ostream>
#include <string>
#include <string_view>

#include "transformers.h"

// druh vety podle koncove interpunkce
enum class Druh_Vety {
	Oznamovaci,	// .
	Tazaci,		// ?
	Neukoncena	// text skoncil bez interpunkce
};

// jedna veta; text je ulozen BEZ koncove interpunkce, tu urcuje druh
class Veta {
	private:
		std::string mText;
		Druh_Vety mDruh;

	public:
		Veta(std::string text, Druh_Vety druh);

		// uplna copy a move semantika (clenove se umi kopirovat i presouvat sami)
		Veta(const Veta& other) = default;
		Veta(Veta&& other) noexcept = default;
		Veta& operator=(const Veta& other) = default;
		Veta& operator=(Veta&& other) noexcept = default;
		~Veta() = default;

		// pripoji slovo na konec vety, pred interpunkci
		Veta& operator+=(std::string_view slovo);

		Druh_Vety Get_Druh() const {
			return mDruh;
		}

		// pocet znaku vcetne koncove interpunkce
		std::size_t Get_Char_Count() const;

		std::size_t Get_Word_Count() const;

		// vrati novou vetu, jejiz znaky prosly transformaci T
		template<Char_Transformer T>
		Veta Transform() const {
			const T transformer{};
			Veta result{ *this };
			for (char& c : result.mText) {
				c = transformer(c);
			}
			return result;
		}

		friend std::ostream& operator<<(std::ostream& os, const Veta& veta);
};
