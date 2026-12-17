#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include <fstream>
#include "brudnopis_klasy.h"



class Menu {
private:
    sf::Text& text_easy;
    sf::Text& text_medium;
    sf::Text& text_hard;
    sf::Text& text_wynik;
    sf::Text& text_nowa_gra;
    sf::Text& text_menu;
    sf::Text& text_wczytaj_gre;
    sf::Text& text_zapisz_gre;
    sf::Text& text_przegrana;
    sf::Text& text_wygrana;

public:
    int opcje_menu = 0;
    int opcje_wygrana_przegrana = 0;
    int opcje_pauza = 0;
    Menu(sf::Text& text_easy, sf::Text& text_medium, sf::Text& text_hard, sf::Text& Stext_wynik, sf::Text& Stext_nowa_gra, sf::Text& Stext_menu,
    sf::Text& Stext_zapisz_gre, sf::Text& Stext_wczytaj_gre,  sf::Text& Stext_przegrana,  sf::Text& Stext_wygrana) 
    : text_easy(text_easy), text_medium(text_medium), text_hard(text_hard),
    text_wynik(Stext_wynik), text_nowa_gra(Stext_nowa_gra), text_menu(Stext_menu),
    text_zapisz_gre(Stext_zapisz_gre), text_wczytaj_gre(Stext_wczytaj_gre), text_przegrana(Stext_przegrana), text_wygrana(Stext_wygrana)
    {}

    void draw_menu(sf::RenderTarget& target) {
        target.draw(text_easy);
        target.draw(text_medium);
        target.draw(text_hard);
        target.draw(text_wczytaj_gre);
    }

    void draw_w_trakcie_pauzy(sf::RenderTarget& target, int punkty){
        text_wynik.setString("Zdobyte punkty: " + std::to_string(punkty) + "/42");
        target.draw(text_wynik);
        target.draw(text_nowa_gra);
        target.draw(text_menu);
        target.draw(text_zapisz_gre);
    }
    void draw_po_przegranej(sf::RenderTarget& target, int punkty){
        text_wynik.setString("Zdobyte punkty: " + std::to_string(punkty) + "/42");
        target.draw(text_przegrana);
        target.draw(text_wynik);
        target.draw(text_nowa_gra);
        target.draw(text_menu);
    }
    void draw_po_wygranej(sf::RenderTarget& target, int punkty){
        text_wynik.setString("Zdobyte punkty: " + std::to_string(punkty) + "/42");
        target.draw(text_wygrana);
        target.draw(text_wynik);
        target.draw(text_nowa_gra);
        target.draw(text_menu);

    }


    // int get_opcje_poziom_trudnosci() {return opcje_poziom_trudnosci;}
    // int get_opcje_ekran_po_grze() {return opcje_ekran_po_grze;}
    void zmien_kolor_tekstu_menu();
    void zmien_kolor_tekstu_przegrana_wygrana();
    void zmien_kolor_tekstu_pauza();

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



const std::array<sf::Color, 4>Stone::m_colorLUT = {
        sf::Color::Transparent,
        sf::Color::Red,
        sf::Color::Yellow,
        sf::Color::Blue,

    };

int main()
{
    const float WIDTH = 800.f;
    const float HEIGHT = 600.f;
    sf::RenderWindow window(sf::VideoMode({800u, 600u}), "Arcanoid");
    window.setFramerateLimit(60);
    sf::Font font;
    if (!font.openFromFile("arial.ttf"))
    {
        std::cout << "Nie udalo sie wczytac czcionki" << std::endl;
        return 1;
    }

    
    sf::Text text_easy(font, "Easy", 48);
    text_easy.setFillColor(sf::Color::Blue);
    sf::FloatRect easy_bounds = text_easy.getLocalBounds();
    text_easy.setOrigin({easy_bounds.size.x / 2.f, easy_bounds.size.y / 2.f});
    text_easy.setPosition({800/2, 600/2});

    sf::Text text_medium(font, "Medium", 48);
    text_medium.setFillColor(sf::Color::Blue);
    sf::FloatRect medium_bounds = text_medium.getLocalBounds();
    text_medium.setOrigin({medium_bounds.size.x / 2.f, medium_bounds.size.y / 2.f});
    text_medium.setPosition({800/2, 600/2 + 50});

    sf::Text text_hard(font, "Hard", 48);
    text_hard.setFillColor(sf::Color::Blue);
    sf::FloatRect hard_bounds = text_hard.getLocalBounds();
    text_hard.setOrigin({hard_bounds.size.x / 2.f, hard_bounds.size.y / 2.f});
    text_hard.setPosition({800/2, 600/2 + 100});
    
    sf::Text text_wynik(font, "Punkty: (?)/42", 48);
    text_wynik.setFillColor(sf::Color::Blue);
    sf::FloatRect wynik_bounds = text_wynik.getLocalBounds();
    text_wynik.setOrigin({wynik_bounds.size.x / 2.f, wynik_bounds.size.y / 2.f});
    text_wynik.setPosition({800/2, 600/2});

    sf::Text text_nowa_gra(font, "Nowa Gra", 48);
    text_nowa_gra.setFillColor(sf::Color::Blue);
    sf::FloatRect nowa_gra_bounds = text_nowa_gra.getLocalBounds();
    text_nowa_gra.setOrigin({nowa_gra_bounds.size.x / 2.f, nowa_gra_bounds.size.y / 2.f});
    text_nowa_gra.setPosition({800/2, 600/2 + 50});

    sf::Text text_menu(font, "Wroc do menu", 48);
    text_menu.setFillColor(sf::Color::Blue);
    sf::FloatRect menu_bounds = text_menu.getLocalBounds();
    text_menu.setOrigin({menu_bounds.size.x / 2.f, menu_bounds.size.y / 2.f});
    text_menu.setPosition({800/2, 600/2 + 100});

    sf::Text text_wczytaj_gre(font, "Wczytaj wczesniejsza gre", 48);
    text_wczytaj_gre.setFillColor(sf::Color::Blue);
    sf::FloatRect wczytaj_gre_bounds = text_wczytaj_gre.getLocalBounds();
    text_wczytaj_gre.setOrigin({wczytaj_gre_bounds.size.x / 2.f, wczytaj_gre_bounds.size.y / 2.f});
    text_wczytaj_gre.setPosition({800/2, 600/2 - 50});

    sf::Text text_zapisz_gre(font, "Zapisz gre", 48);
    text_wczytaj_gre.setFillColor(sf::Color::Blue);
    sf::FloatRect zapisz_gre_bounds = text_zapisz_gre.getLocalBounds();
    text_zapisz_gre.setOrigin({zapisz_gre_bounds.size.x / 2.f, zapisz_gre_bounds.size.y / 2.f});
    text_zapisz_gre.setPosition({800/2, 600/2 + 150});

    sf::Text text_wygrana(font, "Wygrana!", 48);
    text_wygrana.setFillColor(sf::Color::Blue);
    sf::FloatRect wygrana_bounds = text_zapisz_gre.getLocalBounds();
    text_wygrana.setOrigin({wygrana_bounds.size.x / 2.f, wygrana_bounds.size.y / 2.f});
    text_wygrana.setPosition({800/2, 600/2 - 50});

    sf::Text text_przegrana(font, "Przegrano!", 48);
    text_wygrana.setFillColor(sf::Color::Blue);
    sf::FloatRect przegrana_bounds = text_zapisz_gre.getLocalBounds();
    text_przegrana.setOrigin({przegrana_bounds.size.x / 2.f, przegrana_bounds.size.y / 2.f});
    text_przegrana.setPosition({800/2, 600/2 - 50});





    enum class GameState { Menu, Playing, Exiting, Pauza, Wygrana, Przegrana };
    Menu menu(text_easy, text_medium, text_hard, text_wynik, text_nowa_gra, text_menu, text_zapisz_gre, text_wczytaj_gre, text_przegrana, text_wygrana);
    GameState currentState = GameState::Menu;
    Game game(WIDTH, HEIGHT); // Załaduje pilke, paletkę, bloki
    sf::Clock clock;

    while (window.isOpen())
    {
        sf::Time dt = clock.restart();

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

                if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.opcje_menu == 2 && currentState == GameState::Menu)
                    {
                        currentState = GameState::Playing;
                        game.SetPilka_difficulty(0);
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.opcje_menu == 1 && currentState == GameState::Menu)
                    {
                        currentState = GameState::Playing;
                        game.SetPilka_difficulty(1);
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.opcje_menu == 0 && currentState == GameState::Menu)
                    {
                        currentState = GameState::Playing;
                        game.SetPilka_difficulty(2);
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.opcje_menu == 3 && currentState == GameState::Menu)
                    {
                        game.wczytaj_zapisana_gre();
                        currentState = GameState::Playing;
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.opcje_pauza == 2 && (currentState == GameState::Pauza))
                    {
                        game.reset_pilka_paletka();
                        game.reset_bloki();
                        currentState = GameState::Playing;
                        
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.opcje_pauza == 1 && (currentState == GameState::Pauza))
                    {
                        game.reset_pilka_paletka();
                        game.reset_bloki();
                        currentState = GameState::Menu;
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.opcje_pauza == 0 &&  (currentState == GameState::Pauza)){
                            game.zapisz_gre();
                            //game.wczytaj_zapisaną_gre();
                            game.stworz_plik();
                            std::cout << "Zapisano gre." << std::endl;
                    }

                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = GameState::Exiting;
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up  && currentState == GameState::Menu)
                    {
                        if(menu.opcje_menu !=3)
                        {
                            menu.opcje_menu++;
                            std::cout << menu.opcje_menu << '\n';
                        }
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Down && currentState == GameState::Menu)
                    {
                        if(menu.opcje_menu !=0)
                        {
                            menu.opcje_menu--;
                            std::cout << menu.opcje_menu << '\n';
                        }
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up && (currentState == GameState::Pauza))
                    {
                        if(menu.opcje_pauza !=2)
                        {
                            menu.opcje_pauza++;
                        }
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Down && (currentState == GameState::Pauza))
                    {
                        if(menu.opcje_pauza !=0)
                        {
                            menu.opcje_pauza--;
                        }
                    }
                    if(keyPressed->scancode == sf::Keyboard::Scancode::Down && ((currentState == GameState::Wygrana) || (currentState == GameState::Przegrana))){
                        if(menu.opcje_wygrana_przegrana !=0)
                        {
                            menu.opcje_wygrana_przegrana--;
                        }
                    }
                    if(keyPressed->scancode == sf::Keyboard::Scancode::Up && ((currentState == GameState::Wygrana) || (currentState == GameState::Przegrana))){
                        if(menu.opcje_wygrana_przegrana !=1)
                        {
                            menu.opcje_wygrana_przegrana++;
                        }
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.opcje_wygrana_przegrana == 1 && ((currentState == GameState::Przegrana) || currentState == GameState::Wygrana)){
                        game.reset_bloki();
                        game.reset_pilka_paletka();
                        currentState = GameState::Playing;
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.opcje_wygrana_przegrana == 0 && ((currentState == GameState::Przegrana) || currentState == GameState::Wygrana)){
                        game.reset_bloki();
                        game.reset_pilka_paletka();
                        currentState = GameState::Menu;
                    }

                    if (keyPressed->scancode == sf::Keyboard::Scancode::P){
                        if(currentState == GameState::Playing){
                            std::cout << "Wcisnieto P" << std::endl;
                            
                            currentState = GameState::Pauza;
                        }
                        else if(currentState == GameState::Pauza){
                            currentState = GameState::Playing;
                        }
                    }

                }
        }
            
            window.clear();
            if(currentState == GameState::Menu)
            {
                menu.zmien_kolor_tekstu_menu();
                menu.draw_menu(window);
            }
            if(currentState == GameState::Przegrana){
                menu.zmien_kolor_tekstu_przegrana_wygrana();
                menu.draw_po_przegranej(window, game.policz_punkty());
            }
            if(currentState == GameState::Wygrana){
                menu.zmien_kolor_tekstu_przegrana_wygrana();
                menu.draw_po_wygranej(window, game.policz_punkty());
            }
            if(currentState == GameState::Pauza){
                menu.zmien_kolor_tekstu_pauza();
                menu.draw_w_trakcie_pauzy(window, game.policz_punkty());

            }
            

            if(currentState == GameState::Playing)
            {
                
                int status_gry = game.update(dt);
                game.render(window); 
                if(status_gry == 1){                      
                    std::cout << "MISS! KONIEC GRY\n"; 
                    std::cout << "Zniszczyles: " << game.policz_punkty() << " Blokow"<< std::endl; 
                    currentState = GameState::Przegrana;
                }
                if(status_gry == 2){                      
                    std::cout << "Wygrales! Zniszczono wszystkie bloki!\n"; 
                    std::cout << "Zniszczyles: " << game.policz_punkty() << " Blokow"<< std::endl; 
                    currentState = GameState::Wygrana;
                    
                }
            }
            if(currentState == GameState::Exiting){
                window.close();
            }
            
            
            window.display();
            

        }

        
}