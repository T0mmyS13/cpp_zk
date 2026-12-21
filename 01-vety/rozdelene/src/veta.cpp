#include "veta.h"

#include <sstream>
#include <utility>

Veta::Veta(std::string text, Druh_Vety druh)
	: mText{ std::move(text) }, mDruh{ druh } {
	//
}

Veta& Veta::operator+=(std::string_view slovo) {
	if (!mText.empty() && !slovo.empty()) {
		mText += ' ';
	}
	mText += slovo;
	return *this;
}

std::size_t Veta::Get_Char_Count() const {
	return mText.size() + (mDruh == Druh_Vety::Neukoncena ? 0 : 1);
}

std::size_t Veta::Get_Word_Count() const {
	std::istringstream iss{ mText };
	std::string slovo;
	std::size_t count = 0;
	while (iss >> slovo) {
		count++;
	}
	return count;
}

std::ostream& operator<<(std::ostream& os, const Veta& veta) {
	os << veta.mText;
	switch (veta.mDruh) {
		case Druh_Vety::Oznamovaci:
			os << '.';
			break;
		case Druh_Vety::Tazaci:
			os << '?';
			break;
		case Druh_Vety::Neukoncena:
			break;
	}
	return os;
}
