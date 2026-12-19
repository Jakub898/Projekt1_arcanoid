#include <SFML/Graphics.hpp>

class Menu {
private:
    float m_width;
    float m_height;
    sf::Text text_easy;
    sf::Text text_medium;
    sf::Text text_hard;
    sf::Text text_wynik;
    sf::Text text_nowa_gra;
    sf::Text text_menu;
    sf::Text text_wczytaj_gre;
    sf::Text text_zapisz_gre;
    sf::Text text_przegrana;
    sf::Text text_wygrana;
    sf::Text text_exit;
    sf::Text text_pauza;
    sf::Text text_zapisano_gre;
    sf::Text text_poziom_trudnosci;
    int aktualnie_wybrany_poziom_trudnosci = 0;

    sf::Text tworzenie_napisu(const sf::Font& font, const std::string& napis, float x, float y, int rozmiar, sf::Color kolor) {
        sf::Text tekst(font, napis, rozmiar);
        tekst.setFillColor(kolor);
        sf::FloatRect bounds = tekst.getLocalBounds();
        tekst.setOrigin({bounds.size.x / 2.f, bounds.size.y / 2.f});
        tekst.setPosition({x, y});
        return tekst;
    }


public:
    int opcje_menu = 0;
    int opcje_wygrana_przegrana = 0;
    int opcje_pauza = 0;

   Menu(const sf::Font& font, float width, float height)
    : m_width(width), m_height(height),
      text_easy(tworzenie_napisu(font, "Easy", width / 2, height / 2, 48, sf::Color::Blue)),
      text_medium(tworzenie_napisu(font, "Medium", width / 2, height / 2 + 50, 48, sf::Color::Blue)),
      text_hard(tworzenie_napisu(font, "Hard", width / 2, height / 2 + 100, 48, sf::Color::Blue)),
      text_nowa_gra(tworzenie_napisu(font, "Nowa Gra", width / 2, height / 2 + 50, 48, sf::Color::Blue)),
      text_menu(tworzenie_napisu(font, "Wroc do menu", width / 2, height / 2 + 100, 48, sf::Color::Blue)),
      text_wczytaj_gre(tworzenie_napisu(font, "Wczytaj gre", width / 2, height / 2 - 50, 48, sf::Color::Blue)),
      text_zapisz_gre(tworzenie_napisu(font, "Zapisz gre", width / 2, height / 2 + 150, 48, sf::Color::Blue)),
      text_przegrana(tworzenie_napisu(font, "Przegrano!", width / 2, height / 2 - 50, 48, sf::Color::Blue)),
      text_wygrana(tworzenie_napisu(font, "Wygrano!", width / 2, height / 2 - 50, 48, sf::Color::Blue)),
      text_exit(tworzenie_napisu(font, "ESC:EXIT", width - 75.f, 10.f, 24, sf::Color::Blue)),
      text_pauza(tworzenie_napisu(font, "P:Pauza", width - 200.f, 10.f, 24, sf::Color::Blue)),
      text_zapisano_gre(tworzenie_napisu(font, "Zapisano", width/2, height/2 + 200, 24, sf::Color(255, 165, 0))),
      text_wynik(font, "", 48), // nie ma jeszcze  tekstu wiec nie da sie wysrodkowac
      text_poziom_trudnosci(font, "", 18) // nie ma jeszcze tekstu wiec nie da sie wysrodkowac
    {}
        
    

    


    void draw_menu(sf::RenderTarget& target) {
        target.draw(text_easy);
        target.draw(text_medium);
        target.draw(text_hard);
        target.draw(text_wczytaj_gre);
        target.draw(text_exit);
        
    }

    void draw_w_trakcie_pauzy(sf::RenderTarget& target, int punkty){
        text_wynik.setString("Zdobyte punkty: " + std::to_string(punkty) + "/42");
        text_wynik.setFillColor(sf::Color::Blue);
        sf::FloatRect wynik_bounds = text_wynik.getLocalBounds();
        text_wynik.setOrigin({wynik_bounds.size.x / 2.f, wynik_bounds.size.y / 2.f});
        text_wynik.setPosition({800/2, 600/2});
        target.draw(text_wynik);
        target.draw(text_nowa_gra);
        target.draw(text_menu);
        target.draw(text_zapisz_gre);
        target.draw(text_exit);
        target.draw(text_pauza);
    }
    void draw_po_przegranej(sf::RenderTarget& target, int punkty){
        text_wynik.setString("Zdobyte punkty: " + std::to_string(punkty) + "/42");
        text_wynik.setFillColor(sf::Color::Blue);
        sf::FloatRect wynik_bounds = text_wynik.getLocalBounds();
        text_wynik.setOrigin({wynik_bounds.size.x / 2.f, wynik_bounds.size.y / 2.f});
        text_wynik.setPosition({800/2, 600/2});
        target.draw(text_przegrana);
        target.draw(text_wynik);
        target.draw(text_nowa_gra);
        target.draw(text_menu);
        target.draw(text_exit);
    }
    void draw_po_wygranej(sf::RenderTarget& target, int punkty){
        text_wynik.setString("Zdobyte punkty: " + std::to_string(punkty) + "/42");
        text_wynik.setFillColor(sf::Color::Blue);
        sf::FloatRect wynik_bounds = text_wynik.getLocalBounds();
        text_wynik.setOrigin({wynik_bounds.size.x / 2.f, wynik_bounds.size.y / 2.f});
        text_wynik.setPosition({800/2, 600/2});
        target.draw(text_wygrana);
        target.draw(text_wynik);
        target.draw(text_nowa_gra);
        target.draw(text_menu);
        target.draw(text_exit);

    }

    void draw_trakcie_gry(sf::RenderTarget& target){
        target.draw(text_exit);
        target.draw(text_pauza);
    }

    void draw_zapisano_gre(sf::RenderTarget& target){
        target.draw(text_zapisano_gre);
    }

    void draw_poziom_trudnosci(sf::RenderTarget& target, float vx, float vy);
    void zmien_kolor_tekstu_menu();
    void zmien_kolor_tekstu_przegrana_wygrana();
    void zmien_kolor_tekstu_pauza();
    void set_aktualny_poziom_trudnosci(int number){
        aktualnie_wybrany_poziom_trudnosci = number;
    }
    int get_aktualny_poziom_trudnosci() const { return aktualnie_wybrany_poziom_trudnosci; }

};


void Menu::zmien_kolor_tekstu_menu(){
    switch(opcje_menu){  
        case 3:
        text_easy.setFillColor(sf::Color::Blue);
        text_medium.setFillColor(sf::Color::Blue);
        text_hard.setFillColor(sf::Color::Blue);
        text_wczytaj_gre.setFillColor(sf::Color::Red);
        break;
        case 2:
        text_easy.setFillColor(sf::Color::Red);
        text_medium.setFillColor(sf::Color::Blue);
        text_hard.setFillColor(sf::Color::Blue);
        text_wczytaj_gre.setFillColor(sf::Color::Blue);
        break;
        case 1:
        text_easy.setFillColor(sf::Color::Blue);
        text_medium.setFillColor(sf::Color::Red);
        text_hard.setFillColor(sf::Color::Blue);
        text_wczytaj_gre.setFillColor(sf::Color::Blue);

        break;
        case 0:
        text_easy.setFillColor(sf::Color::Blue);
        text_medium.setFillColor(sf::Color::Blue);
        text_hard.setFillColor(sf::Color::Red);
        text_wczytaj_gre.setFillColor(sf::Color::Blue);
    }
}

void Menu::zmien_kolor_tekstu_przegrana_wygrana(){
    switch(opcje_wygrana_przegrana){
        case 1:
        text_nowa_gra.setFillColor(sf::Color::Red);
        text_menu.setFillColor(sf::Color::Blue);
        text_przegrana.setFillColor(sf::Color::Blue);
        text_wygrana.setFillColor(sf::Color::Blue);
        break;
        case 0:
        text_nowa_gra.setFillColor(sf::Color::Blue);
        text_menu.setFillColor(sf::Color::Red);
        text_przegrana.setFillColor(sf::Color::Blue);
        text_wygrana.setFillColor(sf::Color::Blue);
        break;
        
              
    }
}

void Menu::zmien_kolor_tekstu_pauza(){
    switch(opcje_pauza){
        case 2:
        text_nowa_gra.setFillColor(sf::Color::Red);
        text_menu.setFillColor(sf::Color::Blue);
        text_zapisz_gre.setFillColor(sf::Color::Blue);
        break;
        case 1:
        text_nowa_gra.setFillColor(sf::Color::Blue);
        text_menu.setFillColor(sf::Color::Red);
        text_zapisz_gre.setFillColor(sf::Color::Blue);
        break;
        case 0:
        text_nowa_gra.setFillColor(sf::Color::Blue);
        text_menu.setFillColor(sf::Color::Blue);
        text_zapisz_gre.setFillColor(sf::Color::Red);
        break;
    }

}

void Menu::draw_poziom_trudnosci(sf::RenderTarget& target, float vx, float vy){
        if(abs(vx) == 360 && abs(vy) == 360){
        text_poziom_trudnosci.setString("Level: Hard");
        text_poziom_trudnosci.setFillColor(sf::Color::Blue);
        sf::FloatRect poziom_bounds = text_poziom_trudnosci.getLocalBounds();
        text_poziom_trudnosci.setOrigin({poziom_bounds.size.x / 2.f, poziom_bounds.size.y / 2.f});
        text_poziom_trudnosci.setPosition({800/2, 600/2 + 270});
        target.draw(text_poziom_trudnosci);
        }
        if(abs(vx) == 240 && abs(vy) == 240){
        text_poziom_trudnosci.setString("Level: Medium");
        text_poziom_trudnosci.setFillColor(sf::Color::Blue);
        sf::FloatRect poziom_bounds = text_poziom_trudnosci.getLocalBounds();
        text_poziom_trudnosci.setOrigin({poziom_bounds.size.x / 2.f, poziom_bounds.size.y / 2.f});
        text_poziom_trudnosci.setPosition({800/2, 600/2 + 270});
        target.draw(text_poziom_trudnosci);
        }
        if(abs(vx) == 120 && abs(vy) == 120){
        text_poziom_trudnosci.setString("Level: Easy");
        text_poziom_trudnosci.setFillColor(sf::Color::Blue);
        sf::FloatRect poziom_bounds = text_poziom_trudnosci.getLocalBounds();
        text_poziom_trudnosci.setOrigin({poziom_bounds.size.x / 2.f, poziom_bounds.size.y / 2.f});
        text_poziom_trudnosci.setPosition({800/2, 600/2 + 270});
        target.draw(text_poziom_trudnosci);
        }
    }