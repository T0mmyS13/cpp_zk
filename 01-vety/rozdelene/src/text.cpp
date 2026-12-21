#include "text.h"

#include <algorithm>
#include <fstream>
#include <numeric>
#include <stdexcept>
#include <string>
#include <utility>

void Text::Load(const std::filesystem::path& cesta) {
	if (!std::filesystem::exists(cesta)) {
		throw std::runtime_error("vstupni soubor neexistuje: " + cesta.string());
	}
	if (std::filesystem::is_directory(cesta)) {
		throw std::runtime_error("vstupni cesta je adresarem: " + cesta.string());
	}
	if (!std::filesystem::is_regular_file(cesta)) {
		throw std::runtime_error("vstupni cesta neni bezny soubor: " + cesta.string());
	}

	std::ifstream ifs{ cesta };
	if (!ifs) {
		throw std::runtime_error("vstupni soubor nelze otevrit: " + cesta.string());
	}

	mVety = Parse(ifs);
}

std::vector<Veta> Text::Parse(std::istream& is) {
	std::vector<Veta> vety;
	std::string aktualni;

	// ulozi rozpracovanou vetu a zacne novou
	const auto uloz = [&](Druh_Vety druh) {
		if (!aktualni.empty() && aktualni.back() == ' ') {
			aktualni.pop_back();
		}
		if (!aktualni.empty()) {
			vety.emplace_back(std::move(aktualni), druh);
		}
		aktualni.clear();
	};

	char c;
	while (is.get(c)) {
		switch (c) {
			case '.':
				uloz(Druh_Vety::Oznamovaci);
				break;
			case '?':
				uloz(Druh_Vety::Tazaci);
				break;
			case ' ':
			case '\t':
			case '\r':
			case '\n':
				// bile znaky sloucit do jedne mezery, na zacatku vety zahodit
				if (!aktualni.empty() && aktualni.back() != ' ') {
					aktualni += ' ';
				}
				break;
			default:
				// pismena a carka jsou soucasti vety
				aktualni += c;
				break;
		}
	}

	uloz(Druh_Vety::Neukoncena);
	return vety;
}

Veta& Text::Get_Last() {
	if (mVety.empty()) {
		throw std::out_of_range("text neobsahuje zadnou vetu");
	}
	return mVety.back();
}

std::size_t Text::Get_Sentence_Count(Druh_Vety druh) const {
	return static_cast<std::size_t>(std::count_if(mVety.begin(), mVety.end(),
		[druh](const Veta& veta) { return veta.Get_Druh() == druh; }));
}

std::size_t Text::Get_Word_Count() const {
	return std::accumulate(mVety.begin(), mVety.end(), std::size_t{ 0 },
		[](std::size_t sum, const Veta& veta) { return sum + veta.Get_Word_Count(); });
}

std::size_t Text::Get_Char_Count() const {
	return std::accumulate(mVety.begin(), mVety.end(), std::size_t{ 0 },
		[](std::size_t sum, const Veta& veta) { return sum + veta.Get_Char_Count(); });
}

std::ostream& operator<<(std::ostream& os, const Text& text) {
	bool prvni = true;
	for (const Veta& veta : text.mVety) {
		if (!prvni) {
			os << ' ';
		}
		os << veta;
		prvni = false;
	}
	return os;
}
