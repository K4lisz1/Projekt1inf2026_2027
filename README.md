## Przebieg prac nad projektem

Projekt gry Arkanoid (C++) rozwijałem stopniowo w kolejnych etapach:

### Etap 1 – Konfiguracja i podstawy
- Skonfigurowałem kompilator MinGW (`g++`) i podłączyłem bibliotekę SFML 3.1.0 w VS Code (skrypt `run.bat`).
- Nauczyłem się tworzyć okno gry, główną pętlę i rysować proste kształty.

### Etap 2 – Paletka i piłka
- Napisałem klasę `Paletka` (`paletka.h`) ze sterowaniem w lewo/prawo i blokadą przy krawędziach ekranu.
- Napisałem klasę `Pilka` (`pilka.h`) z ruchem, odbijaniem od ścian oraz odbijaniem od paletki.

### Etap 3 – Bloki (`Stone`)
- Dodałem klasę `Stone` (`Stone.h`) dziedziczącą po `sf::RectangleShape`.
- Każdy blok ma punkty życia (HP) i po trafieniu zmienia kolor (niebieski -> żółty -> czerwony), aż zniknie.

### Etap 4 – Klasa `Game` i menu
- Przeniosłem logikę gry z `main.cpp` do osobnej klasy `Game` (`Game.h`, `Game.cpp`) i wygenerowałem siatkę bloków o wymiarach (6x7).
- Dodałem menu gry (`Menu.h`) z czcionką `arial.ttf` oraz proste przełączanie stanów (`Appstate`: menu, gra, wyjście).

### Etap 5 – Zbijanie bloków i koniec gry
- Dodałem wykrywanie kolizji piłki z blokami (`findIntersection`), odbijanie w dobrą stronę (`bounceX`/`bounceY`) i usuwanie zniszczonych klocków z wektora.
- Dodałem warunek wygranej (po zbiciu wszystkich bloków) i przegranej (gdy piłka spadnie na dół).

### Etap 6 – Zapis, wczytywanie i reset gry
- Stworzyłem klasę `GameState.h`, która zapisuje i wczytuje stan gry (paletkę, piłkę i pozostałe bloki) w pliku `zapis.txt`.
- Podpiąłem zapis i wczytywanie pod klawisze `S`/`L` (oraz `F5`/`F9`) i dodałem opcję wczytania gry w menu.
- Zmieniłem obiekt gry w `main.cpp` na `std::unique_ptr<Game>`, dzięki czemu „Nowa gra” poprawnie resetuje planszę.

### Etap 7 – Praca własna, testy i porządki w terminalu/konsoli
- Napisałem osobny plik `tests.cpp` (odpalany przez `test.bat`), który automatycznie sprawdza działanie klas `Stone`, `Paletka`, `Pilka` i `GameState` bez otwierania okna gry.
- Dodałem plik czcionki `arial.ttf` do folderu projektu - naprawiłem w ten sposób błąd w terminalu pokazujący błąd odczytu czcionki

## Architektura i co odpowiada za jaką część w projekcie 

| Klasa | Struktura | Plik(i) | Do czego służy |
| :--- | :--- | :--- |
| `Appstate` | `main.cpp` | Typ wyliczeniowy (`enum class`) realizujący maszynę stanów aplikacji (`Menu`, `Playing`, `Scores`, `Exiting`). |
| `Menu` | `Menu.h` | Obsługa interfejsu menu głównego, ładowanie czcionki (`arial.ttf`), podświetlanie aktywnej opcji i rysowanie. |
| `Game` | `Game.h`, `Game.cpp` | Główny kontroler rozgrywki — przechowuje obiekty planszy, aktualizuje fizykę i kolizje, obsługuje warunki końca gry oraz deleguje zapis/odczyt stanu. |
| `Paletka` | `paletka.h` | Reprezentacja paletki gracza — ruch w poziomie, ograniczanie pozycji do szerokości ekranu (`clampToBounds`) i rysowanie. |
| `Pilka` | `pilka.h` | Reprezentacja piłki — ruch liniowy, odbicia od ścian (`collideWalls`) i paletki (`collidePaddle`), udostępnianie obrysu kolizji (`getGlobalBounds`). |
| `Stone` | `Stone.h` | Reprezentacja pojedynczego bloku dziedzicząca po `sf::RectangleShape` — obsługa trafień (`trafienie`), tabela kolorów (`m_colorLUT`) i zniszczenie bloczków (`isDestroyed`). |
| `GameState`, `BlockData` | `Gamestate.h` | Warstwa serializacji (wzorzec Memento / DTO) — przechwytywanie migawki stanu (`capture`), zapis/odczyt plikowy (`saveToFile`, `loadFromFile`) oraz odtwarzanie stanu (`apply`). |

### Menu główne
- **Strzałka w górę / w dół** – wybór pozycji w menu
- **Enter** – zatwierdzenie wybranej opcji 

### Rozgrywka
- **A / D** lub **Strzałka w lewo / w prawo** – ruch paletki
- **S** lub **F5** – zapis aktualnego stanu gry do pliku `zapis.txt`
- **L** lub **F9** – wczytanie ostatniego zapisu z pliku `zapis.txt`
- **Escape** – powrót do menu głównego

## Testy automatyczne

Plik `tests.cpp` pozwala na automatyczne sprawdzenie poprawności działania klas, niezależne od pętli głównej i okna graficznego

### Zakres testów
- **`testStone()`** – początkowe HP, zmiana kolorów (`Blue` → `Yellow` → `Red`), przejście w stan zniszczony przy `HP = 0` oraz brak zejścia poniżej zera przy kolejnych trafieniach.
- **`testPaletka()`** – poprawność przesunięcia w lewo i w prawo oraz blokowanie pozycji na lewej i prawej krawędzi ekranu.
- **`testPilka()`** – aktualizacja pozycji zgodnie z wektorem prędkości, odbicia od ścian, wykrywanie kolizji z paletką oraz brak fałszywych kolizji z daleka.
- **`testGameState()`** – wykonanie migawki stanu, zapis do tymczasowego pliku, ponowny odczyt, pominięcie zniszczonych bloków oraz weryfikacja odtworzonych współrzędnych i prędkości.

Uruchomienie testów jest możliwe po wpisaniu:
.\test.bat
w PowerShell 
