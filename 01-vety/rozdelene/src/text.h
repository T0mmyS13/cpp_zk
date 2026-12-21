#pragma once

#include <cstddef>
#include <filesystem>
#include <istream>
#include <ostream>
#include <vector>

#include "veta.h"

// kontejner vet
class Text {
	private:
		std::vector<Veta> mVety;

	public:
		// nacte text ze souboru; pri chybe vyhodi std::runtime_error a puvodni obsah zachova
		void Load(const std::filesystem::path& cesta);

		// rozdeli proud na vety (oddelene od Load, aby slo testovat bez souboru)
		static std::vector<Veta> Parse(std::istream& is);

		bool Is_Empty() const {
			return mVety.empty();
		}

		// posledni veta; pro prazdny text vyhodi std::out_of_range
		Veta& Get_Last();

		std::size_t Get_Sentence_Count() const {
			return mVety.size();
		}

		std::size_t Get_Sentence_Count(Druh_Vety druh) const;
		std::size_t Get_Word_Count() const;
		std::size_t Get_Char_Count() const;

		// vrati novy text, jehoz vsechny vety prosly transformaci T
		template<Char_Transformer T>
		Text TransformAll() const {
			Text result;
			result.mVety.reserve(mVety.size());
			for (const Veta& veta : mVety) {
				result.mVety.push_back(veta.Transform<T>());
			}
			return result;
		}

		friend std::ostream& operator<<(std::ostream& os, const Text& text);
};
