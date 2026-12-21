#include <cstdlib>
#include <exception>
#include <iostream>

#include "text.h"
#include "transformers.h"

static void Print_Statistics(const Text& text) {
	std::cout << "Pocet vet:    " << text.Get_Sentence_Count() << '\n'
			  << "  oznamovaci: " << text.Get_Sentence_Count(Druh_Vety::Oznamovaci) << '\n'
			  << "  tazaci:     " << text.Get_Sentence_Count(Druh_Vety::Tazaci) << '\n'
			  << "  neukoncene: " << text.Get_Sentence_Count(Druh_Vety::Neukoncena) << '\n'
			  << "Pocet slov:   " << text.Get_Word_Count() << '\n'
			  << "Pocet znaku:  " << text.Get_Char_Count() << '\n';
}

int main(int argc, char** argv) {
	if (argc != 2) {
		std::cerr << "Pouziti: " << argv[0] << " <soubor>" << std::endl;
		return EXIT_FAILURE;
	}

	Text input;

	try {
		input.Load(argv[1]);
		// prazdny soubor: Get_Last vyhodi vyjimku
		input.Get_Last() += "amen";
	} catch (const std::exception& ex) {
		std::cerr << "Chyba pri nacitani: " << ex.what() << std::endl;
		return EXIT_FAILURE;
	}

	Print_Statistics(input);

	const Text out_upper = input.TransformAll<UpperCaseTransformer>();
	const Text out_shift = input.TransformAll<AlphabetShiftTransformer>();

	std::cout << "\nPuvodni:\n" << input << '\n'
			  << "\nUpperCaseTransformer:\n" << out_upper << '\n'
			  << "\nAlphabetShiftTransformer:\n" << out_shift << std::endl;

	return EXIT_SUCCESS;
}
