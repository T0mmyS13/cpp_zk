# Tahák KIV/CPP


Vše je pro C++20 a přeložené v g++. Hledejte přes Ctrl+F.

# Plán na 60 minut

| Čas | Co dělat |
|---|---|
| 0–5 | Přečíst celé zadání, zapsat si body a nejasnosti. **Zeptat se zkoušejícího** (smí se). |
| 5–10 | Projekt, `CMakeLists.txt`, prázdné třídy, první překlad. |
| 10–45 | Úlohy podle bodů. Po každé přeložit a spustit. |
| 45–55 | Okrajové případy: chybí argument, soubor neexistuje, cesta je složka, prázdný soubor. |
| 55–60 | Úklid: `const`, zbytečné kopie, varování překladače, zakomentovaný kód. |

Minimum je 20 bodů ze 40. Radši tři hotové části, které jdou přeložit, než čtyři rozdělané.

**Nejasnosti ve vzorovém zadání, na které se ptát:**

- Ukončuje čárka větu? V řešení ne, je součástí věty.
- Co s textem bez interpunkce na konci? V řešení druh `Neukoncena`.
- Posun `z`: má být `a`? V řešení ano.
- Počítá se do znaků interpunkce a přidané „amen“? V řešení ano.
- Stačí u copy/move `= default`, nebo to chtějí vypsat ručně? Přednáška 03 (8) `= default` uvádí jako běžný způsob, 06 (11–12) ukazuje ruční verzi.

# Kde to je v přednáškách

Číslo je soubor a v závorce slidy. První tabulka má přednost, témata z ní přímo potřebuje vzorové zadání.

| Vzorové zadání chce | Přednáška |
|---|---|
| načíst soubor, rozdělit text | 05 (30–43), 10a string_view (4–5) |
| ověřit cestu, složku | 10a filesystem (18–25) |
| chyby přes výjimky | 04 (14–20) |
| kontejner vět | 02 (8–17) |
| silně typovaný výčet | 01 (8), jen zmínka |
| copy a move | 06 (10–14), `= default` 03 (8–10) |
| `+=`, `<<`, funktor | 03 (26–35) |
| `Transform<T>`, `TransformAll<T>` | 06 (16–28), koncepty 09 (2–16) |

| Další témata | Přednáška |
|---|---|
| RAII, chytré ukazatele | 02 (20–34) |
| virtuální metody, `final`, `const`, `constexpr`, `<=>` | 03 |
| lambdy, algoritmy, ranges, random | 04 |
| vícenásobná dědičnost, přetypování | 05 (2–29) |
| variadické šablony, CRTP, `static_assert` | 07 |
| vlákna, futures, zámky, paralelní algoritmy | 08 |
| korutiny, moduly | 09 (17–47) |
| optional, variant, any, chrono, regex, structured binding | 10a |
| ladění ve Visual Studiu | 10b |
| profilování, úniky paměti | 11 |
| RVO, psaní efektivního kódu | 12 (13–14, 32–44) |
| CMake | 13 (39–49) |

# Pozor, chyby na slidech

Kód ze slidů se bude hodit kopírovat. Tyhle příklady jsou ale chybné nebo nevhodné, většinu jsem ověřil překladem nebo spuštěním:

| Slide | Problém | Správně |
|---|---|---|
| 08 (29) | `workQueue.top()`: `std::queue` metodu `top` nemá | `front()` |
| 08 (29) | podmínka `!empty() && running` při ukončení nikdy neplatí, vlákno čeká navždy | `!empty() or !running` |
| 03 (37–40) | ručně napsaný `<=>` nevytvoří `==` ani `!=` | přidat `operator==`, nebo `<=> = default` |
| 06 (24) | `T& increment(T& v) { return v++; }` se nepřeloží | `return ++v;` |
| 09 (8) | `convertible_to<std::to_string>` | `convertible_to<std::string>` |
| 02 (27) | `return std::move(rect);` brání optimalizaci | `return rect;` |
| 06 (12) | move operace bez `noexcept`: `vector` pak při zvětšování radši kopíruje | přidat `noexcept` |
| 10a (40) | `/ 2 * a` dělí dvěma a násobí `a` | `/ (2.0 * a)` |
| 10a (10) | `std::any v = "retezec"` uloží `const char*`, ne `std::string` | `std::any v = std::string{ "retezec" }` |
| 10a (19) | `path` jde implicitně na `std::string` jen na Linuxu, na Windows ne | `cesta.string()` |

# Za co se strhávají body

Moje kontrola podle kritérií v zadání (funkčnost, konstrukce C++, čitelnost, bezpečnost, efektivita):

- [ ] Metody, které nic nemění, jsou `const`.
- [ ] Velké objekty se předávají jako `const T&`, text jen ke čtení jako `std::string_view`.
- [ ] Žádné `new`/`delete`, místo nich `std::vector`, `std::string`, `std::unique_ptr`.
- [ ] `enum class`, ne `enum`. `constexpr`, ne `#define`.
- [ ] Třída s virtuální metodou má virtuální destruktor, potomci píší `override`.
- [ ] Move konstruktor a move přiřazení jsou `noexcept`.
- [ ] Výjimky se chytají jako `const std::exception&`.
- [ ] Po chybě program skončí s nenulovým kódem. Ukázkový `main` v zadání po `catch` pokračuje dál, to nekopírovat.
- [ ] V hlavičce není `using namespace std;` a je v ní `#pragma once`.
- [ ] Členy se inicializují v konstruktoru za dvojtečkou, ve stejném pořadí, v jakém jsou deklarované.
- [ ] Šablony jsou celé v `.h`, jinak linker hlásí *undefined reference* / *unresolved external*.

# Projekt a překlad

```cmake
cmake_minimum_required(VERSION 3.12)
project(zkouska CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp src/*.h)
add_executable(zkouska ${SOURCES})
```

```sh
cmake -S . -B build
cmake --build build

# bez CMake; sanitizery najdou přístup mimo paměť a nedefinované chování
g++ -std=c++20 -Wall -Wextra -g -fsanitize=address,undefined src/*.cpp -o zkouska
```

Visual Studio: otevřít složku s `CMakeLists.txt`. Argumenty programu se nastavují v konfiguraci ladění. Soubor hledá relativně k pracovnímu adresáři, pro jistotu zadejte absolutní cestu.

# Argumenty, soubory, výjimky

```cpp
std::vector<std::string> Load_Lines(const std::filesystem::path& cesta) {
	if (!std::filesystem::exists(cesta)) {
		throw std::runtime_error("soubor neexistuje: " + cesta.string());
	}
	if (std::filesystem::is_directory(cesta)) {
		throw std::runtime_error("cesta je adresarem: " + cesta.string());
	}

	std::ifstream ifs{ cesta };
	if (!ifs) {
		throw std::runtime_error("soubor nelze otevrit: " + cesta.string());
	}

	std::vector<std::string> radky;
	std::string radek;
	while (std::getline(ifs, radek)) {
		radky.push_back(radek);
	}
	return radky;
}

int Main(int argc, char** argv) {
	if (argc != 2) {
		std::cerr << "Pouziti: " << argv[0] << " <soubor>" << std::endl;
		return EXIT_FAILURE;
	}
	try {
		const auto radky = Load_Lines(argv[1]);
		std::cout << radky.size() << std::endl;
	} catch (const std::exception& ex) {
		std::cerr << "Chyba: " << ex.what() << std::endl;
		return EXIT_FAILURE;
	}
	return EXIT_SUCCESS;
}
```

Celý soubor do řetězce, po znacích, po slovech:

```cpp
std::ifstream ifs{ "vstup.txt" };
std::string obsah{ std::istreambuf_iterator<char>{ ifs }, std::istreambuf_iterator<char>{} };

std::istringstream po_znacich{ obsah };
char c;
while (po_znacich.get(c)) { /* get() nepreskakuje mezery, >> ano */ }

std::istringstream po_slovech{ obsah };
std::string slovo;
while (po_slovech >> slovo) { /* ... */ }
```

Rozdělení podle oddělovače (CSV) a převod na číslo:

```cpp
std::vector<std::string> Split(const std::string& text, char oddelovac) {
	std::vector<std::string> casti;
	std::istringstream iss{ text };
	std::string cast;
	while (std::getline(iss, cast, oddelovac)) {
		casti.push_back(cast);
	}
	return casti;
}

// std::stoi vyhodi invalid_argument / out_of_range, ale "12abc" prijme jako 12
std::optional<int> Parse_Int(std::string_view text) {
	int hodnota = 0;
	const auto [ptr, ec] = std::from_chars(text.data(), text.data() + text.size(), hodnota);
	if (ec != std::errc{} || ptr != text.data() + text.size()) {
		return std::nullopt;
	}
	return hodnota;
}
```

Vlastní výjimka:

```cpp
class CParse_Error : public std::runtime_error {
	public:
		explicit CParse_Error(std::size_t radek)
			: std::runtime_error("chyba na radku " + std::to_string(radek)) {
			//
		}
};
```

# Copy a move sémantika

**Když třída obsahuje jen `string`, `vector` a podobně,** stačí `= default` (takhle je to v řešení vzorového zadání):

```cpp
class Veta {
	private:
		std::string mText;

	public:
		explicit Veta(std::string text) : mText{ std::move(text) } {}

		Veta(const Veta& other) = default;
		Veta(Veta&& other) noexcept = default;
		Veta& operator=(const Veta& other) = default;
		Veta& operator=(Veta&& other) noexcept = default;
		~Veta() = default;
};
```

**Když zkoušející chce ruční verzi,** stejná třída vypsaná:

```cpp
class Veta {
	private:
		std::string mText;
		int mDruh = 0;

	public:
		Veta(std::string text, int druh) : mText{ std::move(text) }, mDruh{ druh } {}

		Veta(const Veta& other) : mText{ other.mText }, mDruh{ other.mDruh } {}

		Veta(Veta&& other) noexcept
			: mText{ std::move(other.mText) }, mDruh{ std::exchange(other.mDruh, 0) } {}

		Veta& operator=(const Veta& other) {
			if (this != &other) {
				mText = other.mText;
				mDruh = other.mDruh;
			}
			return *this;
		}

		Veta& operator=(Veta&& other) noexcept {
			if (this != &other) {
				mText = std::move(other.mText);
				mDruh = std::exchange(other.mDruh, 0);
			}
			return *this;
		}

		~Veta() = default;
};
```

**Když třída sama vlastní paměť** (copy-and-swap, jedno přiřazení pro copy i move):

```cpp
class CBuffer {
	private:
		std::size_t mSize = 0;
		std::unique_ptr<int[]> mData;

	public:
		explicit CBuffer(std::size_t size) : mSize{ size }, mData{ std::make_unique<int[]>(size) } {}

		CBuffer(const CBuffer& other) : CBuffer(other.mSize) {
			std::copy_n(other.mData.get(), mSize, mData.get());
		}

		CBuffer(CBuffer&& other) noexcept
			: mSize{ std::exchange(other.mSize, 0) }, mData{ std::move(other.mData) } {}

		// parametr hodnotou: vznikne kopirovanim nebo presunem podle volani
		CBuffer& operator=(CBuffer other) noexcept {
			std::swap(mSize, other.mSize);
			std::swap(mData, other.mData);
			return *this;
		}
};
```

Pozor: `return std::move(x);` u lokální proměnné nepsat, brání optimalizaci. Stačí `return x;`.

# Operátory

```cpp
class CVector2 {
	private:
		double mX = 0, mY = 0;

	public:
		CVector2(double x, double y) : mX{ x }, mY{ y } {}

		// slozene operatory meni objekt a vraci referenci
		CVector2& operator+=(const CVector2& other) {
			mX += other.mX;
			mY += other.mY;
			return *this;
		}

		// binarni postavit na slozenem; lhs hodnotou = kopie
		friend CVector2 operator+(CVector2 lhs, const CVector2& rhs) {
			lhs += rhs;
			return lhs;
		}

		// ==, !=, <, <=, >, >= po clenech
		friend auto operator<=>(const CVector2&, const CVector2&) = default;

		friend std::ostream& operator<<(std::ostream& os, const CVector2& v) {
			return os << '[' << v.mX << ", " << v.mY << ']';
		}

		friend std::istream& operator>>(std::istream& is, CVector2& v) {
			return is >> v.mX >> v.mY;
		}
};
```

`operator[]` patří do dvojice, jinak nejde použít na `const` objektu. `begin`/`end` zpřístupní třídu pro `for (const auto& x : kontejner)`:

```cpp
class CKontejner {
	private:
		std::vector<std::string> mData;

	public:
		std::string& operator[](std::size_t i) { return mData[i]; }
		const std::string& operator[](std::size_t i) const { return mData[i]; }

		auto begin() { return mData.begin(); }
		auto end() { return mData.end(); }
		auto begin() const { return mData.begin(); }
		auto end() const { return mData.end(); }
};
```

# Silně typovaný výčet

```cpp
enum class Stav { Ceka, Bezi, Hotovo };

std::string_view To_String(Stav stav) {
	switch (stav) {
		case Stav::Ceka: return "ceka";
		case Stav::Bezi: return "bezi";
		case Stav::Hotovo: return "hotovo";
	}
	return "neznamy"; // bez default: prekladac upozorni na chybejici vetev
}
```

# Šablony a koncepty

Metoda parametrizovaná třídou, jako `Transform` ve vzorovém zadání:

```cpp
template<typename T>
concept Char_Transformer = requires(const T t, char c) {
	{ t(c) } -> std::same_as<char>;
};

struct UpperCaseTransformer {
	char operator()(char c) const {
		// bez pretypovani na unsigned char je to pro zaporny char nedefinovane
		return static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
	}
};

class CText {
	private:
		std::string mText;

	public:
		explicit CText(std::string text) : mText{ std::move(text) } {}

		template<Char_Transformer T>
		CText Transform() const {
			CText vysledek{ *this };
			std::transform(mText.begin(), mText.end(), vysledek.mText.begin(), T{});
			return vysledek;
		}
};

CText Pouziti(const CText& text) {
	return text.Transform<UpperCaseTransformer>();
}

// uvnitr jine sablony, kdyz typ objektu zavisi na parametru: nutne slovo "template"
template<typename TObjekt>
auto Genericky(const TObjekt& objekt) {
	return objekt.template Transform<UpperCaseTransformer>();
}
```

Další tvary:

```cpp
// jen potomci daneho predka
struct CZvire { virtual ~CZvire() = default; };
template<std::derived_from<CZvire> T>
std::unique_ptr<CZvire> Vytvor() { return std::make_unique<T>(); }

// jen cisla
template<typename T>
	requires std::is_arithmetic_v<T>
T Dvojnasobek(T x) { return x * 2; }

// libovolny pocet parametru
template<typename... Args>
void Vypis(const Args&... args) {
	((std::cout << args << ' '), ...);
	std::cout << '\n';
}

// vetveni pri prekladu
template<typename T>
std::string Popis(const T& x) {
	if constexpr (std::is_convertible_v<T, std::string>) {
		return x;
	} else {
		return std::to_string(x);
	}
}
```

# Dědičnost a polymorfismus

```cpp
class CTvar {
	public:
		virtual ~CTvar() = default;
		virtual double Get_Obsah() const = 0;
};

class CKruh final : public CTvar {
	private:
		double mPolomer;

	public:
		explicit CKruh(double polomer) : mPolomer{ polomer } {}
		double Get_Obsah() const override { return std::numbers::pi * mPolomer * mPolomer; }
};

double Celkem(const std::vector<std::unique_ptr<CTvar>>& tvary) {
	double soucet = 0;
	for (const auto& tvar : tvary) {
		soucet += tvar->Get_Obsah();
	}
	return soucet;
}

void Pouziti() {
	std::vector<std::unique_ptr<CTvar>> tvary;
	tvary.push_back(std::make_unique<CKruh>(2.0));
	std::cout << Celkem(tvary) << '\n';
}
```

`std::vector<CTvar>` by potomky ořezal (*object slicing*), proto ukazatele. Takový `vector` nejde kopírovat, jen přesunout.

# Kontejnery a algoritmy

| Potřebuji | Použít |
|---|---|
| cokoli bez zvláštního důvodu | `std::vector` |
| klíč → hodnota, seřazeno | `std::map` |
| klíč → hodnota, jen rychlé hledání | `std::unordered_map` |
| unikátní prvky | `std::set`, `std::unordered_set` |
| pevná velikost | `std::array` |
| fronta, přidávání z obou stran | `std::deque`, `std::queue` |

```cpp
std::vector<int> v{ 5, 3, 8, 3, 1 };

std::sort(v.begin(), v.end());                        // vzestupne
std::ranges::sort(v, std::greater{});                 // sestupne
const auto pocet = std::ranges::count_if(v, [](int x) { return x > 2; });
const auto soucet = std::accumulate(v.begin(), v.end(), 0);   // pro double pocatek 0.0!
const auto it = std::ranges::find(v, 8);
if (it != v.end()) { std::cout << *it << '\n'; }
const bool vsechny = std::ranges::all_of(v, [](int x) { return x > 0; });

// odstraneni duplicit (nejdriv seradit)
v.erase(std::unique(v.begin(), v.end()), v.end());

// cetnosti; operator[] chybejici klic vytvori s nulou
std::map<std::string, int> cetnosti;
for (const std::string slovo : { "a", "b", "a" }) { cetnosti[slovo]++; }
for (const auto& [slovo, n] : cetnosti) { std::cout << slovo << ": " << n << '\n'; }
if (const auto f = cetnosti.find("c"); f == cetnosti.end()) { std::cout << "neni\n"; }

// serazeni objektu podle clenu
struct TOsoba { std::string jmeno; int vek; };
std::vector<TOsoba> osoby{ { "Eva", 30 }, { "Jan", 20 } };
std::ranges::sort(osoby, {}, &TOsoba::vek);

std::cout << pocet << soucet << vsechny << '\n';
```

**Mazání při procházení**, častá chyba :

```cpp
std::vector<int> v{ 1, 2, 3, 4 };

// SPATNE: for (auto it = v.begin(); it != v.end(); ++it) if (...) v.erase(it);

std::erase_if(v, [](int x) { return x % 2 == 0; });   // C++20

for (auto it = v.begin(); it != v.end(); ) {          // rucne
	if (*it == 3) {
		it = v.erase(it);
	} else {
		++it;
	}
}
```

Podobně `push_back` může zneplatnit všechny reference a iterátory do `vector`.

# Drobnosti

```cpp
// nahodna cisla: generator vytvorit jednou, ne v kazdem volani
static std::mt19937 engine{ std::random_device{}() };
std::uniform_int_distribution<int> kostka{ 1, 6 };            // vcetne obou mezi
std::uniform_real_distribution<double> realne{ 0.0, 1.0 };    // [0, 1)
std::cout << kostka(engine) << ' ' << realne(engine) << '\n';

// formatovani
std::cout << std::fixed << std::setprecision(2) << 3.14159 << '\n';
std::cout << std::left << std::setw(10) << "jmeno" << std::right << std::setw(5) << 42 << '\n';

// mereni casu
const auto start = std::chrono::steady_clock::now();
const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
	std::chrono::steady_clock::now() - start).count();
std::cout << ms << " ms\n";

// jeden z vice typu
std::variant<int, std::string> hodnota = "text";
std::visit([](const auto& x) { std::cout << x << '\n'; }, hodnota);

// vlakna (na Linuxu pripadne -pthread)
std::mutex zamek;
int citac = 0;
{
	std::vector<std::jthread> vlakna;
	for (int i = 0; i < 4; i++) {
		vlakna.emplace_back([&] {
			const std::scoped_lock lock{ zamek };
			citac++;
		});
	}
} // jthread se pri zaniku sam pripoji (join)
```

# Přetypování

| Cast | Kdy |
|---|---|
| `static_cast` | běžné převody (čísla, `enum class` ↔ číslo) |
| `dynamic_cast` | předek → potomek s kontrolou za běhu; ukazatel vrátí `nullptr`, reference vyhodí `std::bad_cast` |
| `reinterpret_cast` | surové bajty, binární soubory |
| `const_cast` | pokud možno nikdy |
| `(int)x` | nepoužívat |

```cpp
class CRodic { public: virtual ~CRodic() = default; };
class CPotomek : public CRodic { public: int Get_Cislo() const { return 42; } };

void Pouziti(const CRodic& r) {
	if (const auto* p = dynamic_cast<const CPotomek*>(&r)) {
		std::cout << p->Get_Cislo() << '\n';
	}
}
```

Když se `dynamic_cast` opakuje v řetězu `if`, je skoro vždy lepší virtuální metoda.

# Proudy a formátování

Funkce, která bere `std::ostream&` / `std::istream&`, funguje s konzolí, souborem i řetězcem:

```cpp
void Zapis(std::ostream& os, int x) { os << "x = " << x << '\n'; }

void Pouziti() {
	Zapis(std::cout, 1);

	std::ostringstream oss;
	Zapis(oss, 2);
	const std::string text = oss.str();

	std::ofstream ofs{ "vystup.txt", std::ios::app };   // app = pridavat na konec
	Zapis(ofs, 3);
}
```

`std::format` (C++20, starší překladače ho nemají):

```cpp
std::cout << std::format("{} ma {} bodu, prumer {:.2f}\n", "Jan", 20, 3.14159);
std::cout << std::format("[{:>8}] [{:<8}] [{:05}]\n", "vpravo", "vlevo", 42);
```

Binární zápis a čtení struktury (jen typy bez `std::string`, `vector` a ukazatelů):

```cpp
struct THlavicka { std::uint32_t verze; std::uint32_t pocet; };
static_assert(std::is_trivially_copyable_v<THlavicka>);

void Uloz(const std::filesystem::path& cesta, const THlavicka& h) {
	std::ofstream ofs{ cesta, std::ios::binary };
	ofs.write(reinterpret_cast<const char*>(&h), sizeof(h));
	ofs.flush();
	if (!ofs) { throw std::runtime_error("zapis selhal"); }
}

THlavicka Nacti(const std::filesystem::path& cesta) {
	std::ifstream ifs{ cesta, std::ios::binary };
	THlavicka h{};
	if (!ifs.read(reinterpret_cast<char*>(&h), sizeof(h))) {
		throw std::runtime_error("cteni selhalo");
	}
	return h;
}
```

Procházení adresáře a části cesty:

```cpp
for (const auto& polozka : std::filesystem::directory_iterator{ "." }) {
	if (polozka.is_regular_file() && polozka.path().extension() == ".txt") {
		std::cout << polozka.path().filename().string() << ' ' << polozka.file_size() << '\n';
	}
}
```

# Lambdy, funktory a views

| Zápis | Zachytí |
|---|---|
| `[x]` | `x` kopií (uvnitř konstantní) |
| `[&x]` | `x` referencí |
| `[=]` / `[&]` | vše použité kopií / referencí |
| `[this]` | členy objektu |
| `[n = 0]() mutable` | vlastní proměnná, jde měnit |

Lambda, která přežije funkci, nesmí zachytit lokální proměnnou referencí.

```cpp
// libovolna volatelna vec (funkce, lambda, funktor) ulozena do kontejneru
class CAkce {
	private:
		std::map<std::string, std::function<int(int, int)>> mOperace{
			{ "+", [](int a, int b) { return a + b; } },
			{ "*", [](int a, int b) { return a * b; } },
		};

	public:
		// at() vyhodi std::out_of_range, kdyz klic chybi
		int Proved(const std::string& op, int a, int b) const { return mOperace.at(op)(a, b); }
};

// funktor jako sablonovy parametr: bez rezie std::function
template<std::predicate<int> F>
std::size_t Spocitej(const std::vector<int>& v, F podminka) {
	std::size_t n = 0;
	for (const int x : v) {
		if (podminka(x)) { n++; }
	}
	return n;
}
```

```cpp
std::vector<int> v(6);
std::iota(v.begin(), v.end(), 1);                                        // 1..6
std::generate(v.begin(), v.end(), [n = 1]() mutable { return n++; });    // totez

std::vector<int> suda;
std::copy_if(v.begin(), v.end(), std::back_inserter(suda), [](int x) { return x % 2 == 0; });

// views nic nekopiruji, pocitaji se az pri pruchodu
for (const int x : v
		| std::views::filter([](int x) { return x % 2 == 0; })
		| std::views::transform([](int x) { return x * x; })
		| std::views::take(2)) {
	std::cout << x << ' ';      // 4 16
}
for (const int x : v | std::views::reverse) { std::cout << x << ' '; }
std::cout << '\n';
```

# Další operátory

```cpp
class CCitac {
	private:
		int mHodnota = 0;

	public:
		CCitac() = default;
		explicit CCitac(int hodnota) : mHodnota{ hodnota } {}   // explicit: zadny tichy prevod z int

		CCitac& operator++() { ++mHodnota; return *this; }                  // ++c
		CCitac operator++(int) { CCitac stary{ *this }; ++*this; return stary; }  // c++

		explicit operator bool() const { return mHodnota != 0; }            // if (c)
		explicit operator int() const { return mHodnota; }                  // static_cast<int>(c)

		// vlastni <=> potrebuje i vlastni ==
		std::strong_ordering operator<=>(const CCitac& o) const { return mHodnota <=> o.mHodnota; }
		bool operator==(const CCitac& o) const { return mHodnota == o.mHodnota; }
};
```

Vlastní typ jako klíč: `std::map` a `std::set` potřebují `operator<`, `std::unordered_map` potřebuje `==` a `std::hash`:

```cpp
struct TBod {
	int x, y;
	auto operator<=>(const TBod&) const = default;
};

struct TBod_Hash {
	std::size_t operator()(const TBod& b) const {
		return std::hash<int>{}(b.x) * 31 + std::hash<int>{}(b.y);
	}
};

std::set<TBod> serazene;
std::unordered_map<TBod, std::string, TBod_Hash> rychle;
```

Vlastní literál a statický člen:

```cpp
constexpr long double operator""_cm(long double cm) { return cm / 100.0L; }
constexpr auto Vyska = 29.7_cm;

class CObjekt {
	private:
		inline static std::size_t sPocet = 0;   // inline: neni treba definice v .cpp
	public:
		CObjekt() { sPocet++; }
		CObjekt(const CObjekt&) { sPocet++; }
		~CObjekt() { sPocet--; }
		static std::size_t Get_Pocet() { return sPocet; }
};
```

# Sdílené vlastnictví a vlastní RAII

Výchozí volba je `unique_ptr`. `shared_ptr` jen když má objekt opravdu víc vlastníků. `weak_ptr` na zpětný odkaz, jinak se dva objekty drží navzájem a nikdy se neuvolní:

```cpp
class CUzel {
	private:
		std::vector<std::shared_ptr<CUzel>> mDeti;
		std::weak_ptr<CUzel> mRodic;

	public:
		static void Pripoj(const std::shared_ptr<CUzel>& rodic, const std::shared_ptr<CUzel>& dite) {
			rodic->mDeti.push_back(dite);
			dite->mRodic = rodic;
		}

		bool Ma_Rodice() const {
			return mRodic.lock() != nullptr;   // lock() da shared_ptr, nebo prazdny
		}
};
```

```cpp
// zdroj z C API: deleter misto rucniho fclose
struct TFile_Closer { void operator()(std::FILE* f) const { std::fclose(f); } };
using TFile_Ptr = std::unique_ptr<std::FILE, TFile_Closer>;

// vlastni RAII trida: konstruktor ziska, destruktor uvolni, kopie zakazana
class CCasovac {
	private:
		std::string mNazev;
		std::chrono::steady_clock::time_point mStart = std::chrono::steady_clock::now();

	public:
		explicit CCasovac(std::string nazev) : mNazev{ std::move(nazev) } {}
		CCasovac(const CCasovac&) = delete;
		CCasovac& operator=(const CCasovac&) = delete;

		~CCasovac() {
			const auto doba = std::chrono::steady_clock::now() - mStart;
			std::cout << mNazev << ": "
					  << std::chrono::duration_cast<std::chrono::microseconds>(doba).count() << " us\n";
		}
};
```

# Pokročilé šablony

```cpp
// parametr hodnotou
template<typename T, std::size_t N>
class CVektor {
	private:
		std::array<T, N> mData{};

	public:
		T& operator[](std::size_t i) { return mData.at(i); }
		const T& operator[](std::size_t i) const { return mData.at(i); }
		static constexpr std::size_t Size() { return N; }
};

// generovana trida: definice metody mimo telo (porad v .h)
template<typename T>
class CZasobnik {
	private:
		std::vector<T> mData;

	public:
		void Push(T x) { mData.push_back(std::move(x)); }
		T Pop();
		bool Is_Empty() const { return mData.empty(); }
};

template<typename T>
T CZasobnik<T>::Pop() {
	if (mData.empty()) { throw std::out_of_range("zasobnik je prazdny"); }
	T x = std::move(mData.back());
	mData.pop_back();
	return x;
}

// perfect forwarding: predat parametry konstruktoru beze zmeny
template<typename T, typename... Args>
std::unique_ptr<T> Vytvor(Args&&... args) {
	return std::make_unique<T>(std::forward<Args>(args)...);
}

// aplikuje vsechny uvedene transformace za sebou: Aplikuj<A, B, C>(c)
template<typename... Transformace>
char Aplikuj(char c) {
	((c = Transformace{}(c)), ...);
	return c;
}

// specializace pro jeden typ
template<typename T>
struct TNazev { static constexpr std::string_view value = "neco"; };
template<>
struct TNazev<int> { static constexpr std::string_view value = "int"; };
```

**CRTP** (statický polymorfismus, bez `virtual`):

```cpp
template<typename TPotomek>
class CTvar {
	public:
		double Dvojity_Obsah() const {
			return 2 * static_cast<const TPotomek&>(*this).Get_Obsah();
		}
};

class CCtverec : public CTvar<CCtverec> {
	private:
		double mStrana;

	public:
		explicit CCtverec(double strana) : mStrana{ strana } {}
		double Get_Obsah() const { return mStrana * mStrana; }
};
```

Různé potomky CRTP nejde dát do jednoho `vector`, nemají společného předka. Na to je `virtual` nebo `std::variant`.

**Vícenásobná dědičnost:** při společném prarodiči (diamant) musí oba rodiče dědit virtuálně a prarodiče inicializuje až poslední potomek:

```cpp
class COsoba {
	private:
		std::string mJmeno;
	public:
		explicit COsoba(std::string jmeno) : mJmeno{ std::move(jmeno) } {}
		virtual ~COsoba() = default;
		const std::string& Get_Jmeno() const { return mJmeno; }
};
class CStudent : public virtual COsoba {
	public: explicit CStudent(std::string j) : COsoba{ std::move(j) } {}
};
class CZamestnanec : public virtual COsoba {
	public: explicit CZamestnanec(std::string j) : COsoba{ std::move(j) } {}
};
class CPracujici_Student : public CStudent, public CZamestnanec {
	public: explicit CPracujici_Student(const std::string& j) : COsoba{ j }, CStudent{ j }, CZamestnanec{ j } {}
};
```

# Vlákna: výsledky a fronta práce

Spustit výpočet a vyzvednout si výsledek. Výjimka z vlákna se vyhodí až v `get()`:

```cpp
std::future<int> vysledek = std::async(std::launch::async, [] { return 6 * 7; });
std::cout << vysledek.get() << '\n';

std::atomic<int> citac = 0;                // jednoduchy citac bez zamku
{
	std::vector<std::jthread> vlakna;
	for (int i = 0; i < 4; i++) {
		vlakna.emplace_back([&citac] { for (int k = 0; k < 1000; k++) { citac++; } });
	}
}
std::cout << citac << '\n';                // 4000
```

Producent a konzument s korektním ukončením:

```cpp
template<typename T>
class CFronta {
	private:
		std::queue<T> mData;
		mutable std::mutex mMutex;
		std::condition_variable mCv;
		bool mKonec = false;

	public:
		void Push(T x) {
			{
				const std::scoped_lock lock{ mMutex };
				mData.push(std::move(x));
			}
			mCv.notify_one();
		}

		void Ukonci() {
			{
				const std::scoped_lock lock{ mMutex };
				mKonec = true;
			}
			mCv.notify_all();
		}

		// ceka na praci; nullopt = konec a fronta je prazdna
		std::optional<T> Pop() {
			std::unique_lock lock{ mMutex };
			mCv.wait(lock, [this] { return !mData.empty() || mKonec; });
			if (mData.empty()) {
				return std::nullopt;
			}
			T x = std::move(mData.front());
			mData.pop();
			return x;
		}
};
```

Paralelní algoritmus: `#include <execution>` a první parametr `std::execution::par`. V g++ je k tomu potřeba knihovna TBB (`-ltbb`), ve Visual Studiu nic.

# Regulární výrazy, tuple, any

```cpp
// R"(...)" = bez zdvojovani zpetnych lomitek
const std::regex vzor{ R"((\w+)\s*=\s*(\d+))" };

const std::string radek = "vyska = 180";
std::smatch m;
if (std::regex_match(radek, m, vzor)) {             // cely retezec
	std::cout << m[1].str() << " -> " << std::stoi(m[2].str()) << '\n';
}

const std::string text = "a=1, b=22";
for (std::sregex_iterator it{ text.begin(), text.end(), vzor }, konec; it != konec; ++it) {
	std::cout << (*it)[1].str() << ' ';             // vsechny vyskyty
}
std::cout << std::regex_replace(text, std::regex{ R"(\d+)" }, "#") << '\n';

const std::tuple<int, std::string> dvojice{ 5, "pet" };
const auto& [cislo, slovne] = dvojice;
std::cout << cislo << slovne << '\n';

const std::any cokoli = std::string{ "retezec" };
if (const auto* s = std::any_cast<std::string>(&cokoli)) { std::cout << *s << '\n'; }

std::cout << std::numeric_limits<int>::max() << '\n';
```

`std::regex_match` a `std::sregex_iterator` nesmí dostat dočasný řetězec, odkazují do něj.

# Ladění a úniky paměti

- **Visual Studio:** F9 breakpoint, F5 spustit, F10 další řádek, F11 dovnitř funkce, Shift+F11 ven. Na pád se dívat přes okno *Call Stack*.
- **Únik paměti ve Visual Studiu:** na začátek `main` vložit kód níže, po skončení se úniky vypíšou do okna *Output* (jen Debug).
- **Linux:** `valgrind --leak-check=full ./zkouska soubor.txt`, nebo překlad s `-g -fsanitize=address,undefined`.

```cpp
#ifdef _MSC_VER
#include <crtdbg.h>
#endif

int main() {
#ifdef _MSC_VER
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
}
```

# Kostra z 5. 2. 2026

Simulace epidemie s oknem přes knihovnu Fenster. Zadání v zipu nebylo, ale je vidět, že se může **rozšiřovat cizí kód**. Na Linuxu potřebuje balík `libx11-dev`.

| Soubor | Co v něm je |
|---|---|
| `main.cpp` | vytvoření lidí, hlavní smyčka, kreslení |
| `simulation.h/.cpp` | `CHuman` (jeden člověk), `CSimulation` (všichni, krok simulace) |
| `config.h` | konstanty jako makra |
| `helpers/` | kreslení do okna, není třeba měnit |

Chyby, které v ní jsou:

| Kde | Problém | Oprava |
|---|---|---|
| `CSimulation::Step` | `erase(itr)` a pak `++itr`: neplatný iterátor, nedefinované chování | `std::erase_if` |
| `CHuman::Update` | u okraje se směr otočí v každém kroku, člověk se zasekne | podle strany nastavit `±std::abs(mMove_X)` |
| `rand()` | chybí `srand`, každý běh je stejný | `<random>` |
| `Get_Influence_Radius` | `Set_State(Infected)` bez TTL vede na dělení 0/0 | hlídat `mInitial_TTL > 0` |
| konstruktor `CHuman` | jiné pořadí inicializace než deklarace | srovnat pořadí |
| `config.h` | makra bez typu | `inline constexpr` |

# Časté chybové hlášky

| Hláška | Obvyklá příčina |
|---|---|
| `undefined reference` / `unresolved external symbol` | `.cpp` není v projektu, chybí `CTrida::` u definice, nebo je šablona v `.cpp` |
| `multiple definition` / `already defined` | funkce definovaná v `.h` bez `inline` |
| `passing 'const X' as 'this' discards qualifiers` | volání ne-`const` metody na `const` objektu |
| `use of deleted function ... unique_ptr` | kopírování `unique_ptr`; chybí `&` v cyklu nebo `std::move` |
| `cannot declare variable to be of abstract type` | potomek neimplementuje všechny čistě virtuální metody (zkontrolovat `const` a `override`) |
| `does not name a type` | chybí `#include`, nebo se hlavičky vkládají do kruhu (pomůže dopředná deklarace `class X;`) |

# Co hledat na cppreference.com

`rule of three` · `copy assignment operator` · `operator overloading` · `constraints and concepts` · `std::filesystem::is_directory` · `std::erase_if` · `std::ranges::sort` · `std::from_chars` · `std::unique_ptr` · `fold expression`
