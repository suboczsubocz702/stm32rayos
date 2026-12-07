# STM32RayOS

Symulator raycastingu 2.5D działający bezpośrednio na mikrokontrolerze STM32H755ZI-Q. Projekt realizowany w języku C w środowisku bare-metal, bez HAL, LL, CMSIS, zewnętrznego RTOS, gotowych sterowników oraz generatorów kodu.

## Założenia techniczne

| Element | Technologia |
| --- | --- |
| Mikrokontroler | STM32H755ZI-Q (Cortex-M7 / Cortex-M4) |
| Wyświetlacz | Waveshare ST7735S, 160 × 128 px, SPI |
| Sterowanie | Klawiatura Keychron, USB HID |
| Język | C17, ARM Thumb-2 Assembly w niezbędnym zakresie |
| Środowisko | Arch Linux, Vim |
| Kompilacja | ARM GNU Toolchain, GNU Make |
| Debugowanie | OpenOCD, GDB, ST-LINK |
| Renderowanie | Raycasting DDA, software rendering |
| Format kolorów | RGB565 |
| Cel wydajnościowy | 30 FPS (do weryfikacji pomiarami) |

## Roadmap

### Etap 0 — Przygotowanie środowiska (`v0.0.1`)

- [x] Instalacja ARM GNU Toolchain, OpenOCD, GDB i ST-LINK Tools.
- [x] Przygotowanie środowiska Vim.
- [x] Utworzenie struktury katalogów projektu.
- [x] Konfiguracja repozytorium GitHub i pliku `.gitignore`.
- [x] Przygotowanie Makefile oraz konfiguracji OpenOCD.
- [x] Sprawdzenie komunikacji z mikrokontrolerem przez ST-LINK.

**Rezultat:** środowisko gotowe do kompilacji, programowania i debugowania mikrokontrolera.

### Etap 1 — Rozruch bare-metal (`v0.1.0`)

- [x] Analiza mapy pamięci STM32H755.
- [x] Implementacja własnego skryptu linkera.
- [x] Implementacja kodu startowego Cortex-M7 (`startup.s`).
- [x] Przygotowanie tablicy wektorów i `Reset_Handler`.
- [x] Inicjalizacja stosu oraz sekcji `.data` i `.bss`.
- [x] Przekazanie sterowania do funkcji `main()`.
- [x] Implementacja podstawowego `HardFault_Handler`.
- [x] Zapewnienie, że Cortex-M4 nie zakłóca pracy Cortex-M7.
- [x] Bezpośrednia konfiguracja GPIO i uruchomienie diody LED.

**Rezultat:** pierwszy działający program bare-metal bez bibliotek sprzętowych.

### Etap 2 — Podstawowe sterowniki sprzętowe (`v0.2.0`)

- [x] Przygotowanie własnych definicji rejestrów i masek bitowych.
- [ ] Implementacja sterownika RCC i konfiguracja zegarów.
- [ ] Konfiguracja PWR i opóźnień pamięci Flash.
- [ ] Implementacja sterowników GPIO oraz UART.
- [ ] Implementacja SysTick i podstawowego pomiaru czasu.
- [ ] Konfiguracja NVIC i obsługa przerwań.
- [ ] Konfiguracja FPU.
- [ ] Implementacja logowania diagnostycznego i obsługi wyjątków.

**Rezultat:** stabilne środowisko wykonawcze z własnymi sterownikami i diagnostyką przez UART.

### Etap 3 — Sterownik wyświetlacza (`v0.3.0`)

- [ ] Ustalenie połączeń sprzętowych ST7735S.
- [ ] Implementacja sterownika SPI w trybie blokującym.
- [ ] Obsługa sygnałów CS, DC, RST i podświetlenia.
- [ ] Implementacja sekwencji inicjalizacyjnej ST7735S.
- [ ] Konfiguracja orientacji poziomej oraz formatu RGB565.
- [ ] Implementacja adresowania obszaru ekranu.
- [ ] Test wyświetlania pikseli i kolorów.
- [ ] Implementacja framebuffera i przesyłania pełnej klatki.

**Rezultat:** samodzielna obsługa wyświetlacza Waveshare ST7735S.

### Etap 4 — Biblioteka graficzna (`v0.4.0`)

- [ ] Implementacja rysowania pikseli i czyszczenia ekranu.
- [ ] Implementacja rysowania linii, prostokątów i okręgów.
- [ ] Implementacja wypełniania obszarów i clippingu.
- [ ] Implementacja konwersji RGB888 na RGB565.
- [ ] Implementacja renderowania bitmap i tekstu bitmapowego.
- [ ] Oddzielenie biblioteki graficznej od sterownika wyświetlacza.

**Rezultat:** własna biblioteka grafiki rastrowej 2D.

### Etap 5 — Świat i kamera (`v0.5.0`)

- [ ] Implementacja reprezentacji mapy w postaci siatki 2D.
- [ ] Implementacja struktury kamery, wektorów i funkcji matematycznych.
- [ ] Implementacja ruchu oraz obrotu kamery.
- [ ] Implementacja wykrywania kolizji ze ścianami.
- [ ] Implementacja renderowania minimapy.
- [ ] Testowanie ruchu przez UART lub automatyczną trajektorię kamery.

**Rezultat:** działający model świata 2D z kamerą i kolizjami.

### Etap 6 — Silnik raycastingu (`v0.6.0`)

- [ ] Implementacja generowania promieni i pola widzenia kamery.
- [ ] Implementacja algorytmu DDA (Digital Differential Analyzer).
- [ ] Wykrywanie przecięć promieni ze ścianami.
- [ ] Obliczanie odległości prostopadłej i eliminacja efektu fisheye.
- [ ] Implementacja projekcji perspektywicznej ścian.
- [ ] Renderowanie podłogi i sufitu.
- [ ] Implementacja cieniowania oraz teksturowania ścian.
- [ ] Testowanie poprawności renderowania na mapach referencyjnych.

**Rezultat:** działający silnik renderowania środowiska 2.5D na STM32.

### Etap 7 — Klawiatura USB (`v0.7.0`)

- [ ] Weryfikacja zgodności klawiatury Keychron z HID Boot Protocol w trybie przewodowym.
- [ ] Konfiguracja kontrolera USB OTG FS, zegara 48 MHz i zasilania VBUS.
- [ ] Implementacja sterownika kontrolera USB Host.
- [ ] Implementacja wykrywania urządzeń i resetowania magistrali.
- [ ] Implementacja transferów kontrolnych, odczytu deskryptorów i enumeracji.
- [ ] Implementacja adresowania i konfiguracji urządzenia.
- [ ] Implementacja HID Boot Protocol i transferów Interrupt IN.
- [ ] Interpretacja raportów klawiatury oraz obsługa wciśnięć i zwolnień klawiszy.
- [ ] Obsługa odłączenia klawiatury, ponownego podłączenia i błędów transmisji.
- [ ] Integracja klawiatury z silnikiem oraz sterowaniem kamerą.

**Rezultat:** interaktywna symulacja obsługiwana fizyczną klawiaturą USB, bez komputera pośredniczącego.

### Etap 8 — Optymalizacja wydajności (`v0.8.0`)

- [ ] Implementacja profilowania przy użyciu DWT CYCCNT.
- [ ] Pomiar bazowego czasu renderowania i transmisji klatki.
- [ ] Implementacja DMA i asynchronicznego przesyłania obrazu przez SPI.
- [ ] Implementacja podwójnego buforowania (double buffering).
- [ ] Konfiguracja I-Cache i D-Cache oraz zapewnienie spójności danych z DMA.
- [ ] Optymalizacja rozmieszczenia buforów w dostępnych bankach SRAM.
- [ ] Optymalizacja algorytmu DDA i operacji na framebufferze.
- [ ] Implementacja arytmetyki stałoprzecinkowej Q16.16.
- [ ] Porównanie wydajności float, double i fixed-point oraz poziomów optymalizacji kompilatora.
- [ ] Weryfikacja celu 30 FPS i pomiar stabilności czasu klatki.

**Rezultat:** zoptymalizowany i zmierzony pod względem wydajności symulator bare-metal.

### Etap 9 — Autorskie jądro systemowe (`v0.9.0`)

- [ ] Implementacja struktur zadań (TCB) oraz ich stosów.
- [ ] Implementacja schedulera Round Robin.
- [ ] Implementacja przełączania kontekstu z uwzględnieniem FPU.
- [ ] Obsługa wyjątków PendSV i SVC.
- [ ] Implementacja opóźnień i uśpienia zadań.
- [ ] Implementacja kolejek komunikatów i semaforów.
- [ ] Implementacja zarządzania pamięcią i prostego alokatora.
- [ ] Rozdzielenie renderowania, wejścia, transmisji obrazu i diagnostyki na zadania.
- [ ] Testowanie schedulera, synchronizacji i obsługi błędów.

**Rezultat:** wyspecjalizowane jądro systemowe zarządzające zadaniami symulacji.

### Etap 10 — Architektura dwurdzeniowa (`v0.10.0`, opcjonalny)

- [ ] Przygotowanie osobnego kodu startowego i skryptu linkera Cortex-M4.
- [ ] Konfiguracja uruchamiania obu rdzeni.
- [ ] Wydzielenie obszaru pamięci współdzielonej.
- [ ] Implementacja sterownika HSEM i komunikacji międzyrdzeniowej (IPC).
- [ ] Zapewnienie synchronizacji i spójności pamięci między rdzeniami.
- [ ] Przeniesienie obsługi klawiatury i diagnostyki na Cortex-M4.
- [ ] Pozostawienie renderowania i obsługi wyświetlacza na Cortex-M7.
- [ ] Porównanie wydajności wersji jedno- i dwurdzeniowej.

**Rezultat:** heterogeniczny system dwurdzeniowy.

### Etap 11 — Testy, badania i dokumentacja (`v1.0.0`)

- [ ] Testy jednostkowe algorytmów graficznych i matematycznych.
- [ ] Testy poprawności DDA, ruchu i kolizji.
- [ ] Testy integracyjne sterowników SPI, DMA oraz USB.
- [ ] Testy stabilności i długotrwałego działania.
- [ ] Pomiary FPS, czasu renderowania, opóźnienia sterowania i zużycia pamięci.
- [ ] Porównanie metody krokowej z DDA oraz wybranych optymalizacji.
- [ ] Opracowanie i interpretacja wyników eksperymentów.
- [ ] Przygotowanie dokumentacji architektury i schematu połączeń.
- [ ] Przygotowanie instrukcji kompilacji, programowania i obsługi.
- [ ] Przygotowanie dokumentacji końcowej oraz oznaczenie stabilnej wersji Git.

**Rezultat:** udokumentowany, przetestowany projekt gotowy do demonstracji.

## Sterowanie

| Klawisz | Działanie |
| --- | --- |
| W / S | Ruch do przodu / do tyłu |
| A / D | Przesunięcie w lewo / w prawo |
| Q / E | Obrót kamery |
| Strzałki | Alternatywne sterowanie |
| Tab | Przełączanie minimapy |
| F1 | Informacje diagnostyczne |
| Esc | Menu symulacji |

## Dokumentacja techniczna

- RM0399 — STM32H745/755 Reference Manual.
- PM0253 — Cortex-M7 Programming Manual.
- PM0214 — Cortex-M4 Programming Manual.
- UM2408 — STM32H7 Nucleo-144 User Manual.
- ARMv7-M Architecture Reference Manual.
- [Waveshare ST7735S](https://www.waveshare.com/wiki/1.8inch_LCD_Module).
- [USB HID Specification](https://www.usb.org/hid).
- [GNU Linker Documentation](https://sourceware.org/binutils/docs/ld/).
- [OpenOCD Documentation](https://openocd.org/doc/html/).
- [Lode's Raycasting Tutorial](https://lodev.org/cgtutor/raycasting.html).

