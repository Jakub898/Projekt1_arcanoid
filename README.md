Jakub Burczyk
ID: 208836

### O obsłudze gry:

Program to gra arcanoid podczas której użytkownik porusza się paletką za pomocą strzałek lub przycisków A i D. Należy odbijać piłkę paletką,
aby piłka nie dotknęła dolnej części ekranu. Wygrywa się poprzez zniszczenie wszystkich bloków, które mają różne punkty życia(1, 2 lub 3) 
i tracą 1 punkt na każde uderzenie. <br>
Aby uruchomić grę należy za pomocą strzałek wybrać odpowiedni poziom trudności który zmienia prędkość piłki lub wczytać wcześniej zapisaną grę. <br>
Grę możemy zapauzować za pomocą przycisku P. W trakcie pauzy możemy zapisać grę, zresetować grę lub iść do menu. <br>
Program można wyłączyć za pomocą przycisku ESC. <br>
W trakcie pauzy widzimy także ilość zniszczonych bloków. jeśli użytkownik przegra lub wygra, pojawi się o tym informacja, opcja nowej gry i powrotu do menu. 

### Jak uruchomić grę:
Wszystkie pliki należy umieścić w jednym folderze. W folderze powinny znaleźć się także następujące pliki .dll:
- sfml-graphics-3.dll
- sfml-system-3.dll
- sfml-window-3.dll
- libstdc++-6.dll
- libgcc_s_seh-1.dll

W pliku run.bat trzeba podmienić ścieżki do kompilatora, folderu include i lib biblioteki SFML3.1.
Ostatecznie uruchomić program za pomocą pliku "run.bat".

### O kodzie projektu:

Wszystkie klasy przeniosłem do oddzielnych plików nagłówkowych dla lepszej czytelności kodu.

W pliku main.cpp znajduje się:
- okno, 
- obiekt klasy Menu, 
- obiekt klasy Game(który tworzy obiekty: paletke, pilke, bloki, zapis gry)
- obiekt sf::Clock clock dzięki któremu gra działa tak samo bez wzgledu na to ile czasu trwa jedna klatka
- obsługa zdarzeń takich jak: przyciski ESC, P, A, D, strzałka w prawo/lewo, zapis gry, wczytanie zapisu
- tworzę typ wyliczenowy enum class GameState dzięki któremu ustawiam stan programu: Menu, Pauza, Playing, Przegrana, Wygrana

Wykorzystałem hermetyzację pól i stworzyłem gettery i settery, aby móc obługiwać odpowiednie pola obiektów. \
Umieściłem w klasie Game klasy Paletka, Pilka, Stone, Zapis_gry dzięki czemu w main.cpp obsługuję te wszystkie obiekty za pomocą obiektu klasy Game.\
Gra tworzy zapis w pliku tekstowym za pomocą klasy Zapis_gry, dzięki temu poprzednią grę można wczytać nawet po wyłączeniu programu.



