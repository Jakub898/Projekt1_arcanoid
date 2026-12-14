#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include "Pal_pilka_klocki.h"


class Menu {
private:
    sf::Text& text_easy;
    sf::Text& text_medium;
    sf::Text& text_hard;
    sf::Text& text_wynik;
    sf::Text& text_nowa_gra;
    sf::Text& text_poziomy_trudnosci;
public:
    int opcje_poziom_trudnosci = 2;
    int opcje_ekran_po_grze = 0;
    Menu(sf::Text& text_easy, sf::Text& text_medium, sf::Text& text_hard, sf::Text& Stext_wynik, sf::Text& Stext_nowa_gra, sf::Text& Stext_poziomy_trudnosci ) 
    : text_easy(text_easy), text_medium(text_medium), text_hard(text_hard),
    text_wynik(Stext_wynik), text_nowa_gra(Stext_nowa_gra), text_poziomy_trudnosci(Stext_poziomy_trudnosci){
        
    }

    void draw_poziomy_trudnosci(sf::RenderTarget& target) {
        target.draw(text_easy);
        target.draw(text_medium);
        target.draw(text_hard);
    }

    void draw_wyniki(sf::RenderTarget& target, int punkty){
        text_wynik.setString("Zdobyte punkty: " + std::to_string(punkty) + "/42");
        target.draw(text_wynik);
        target.draw(text_nowa_gra);
        target.draw(text_poziomy_trudnosci);

    }


    // int get_opcje_poziom_trudnosci() {return opcje_poziom_trudnosci;}
    int get_opcje_ekran_po_grze() {return opcje_ekran_po_grze;}
    void zmien_kolor_tekstu_poziomy_trudnosci();
    void zmien_kolor_tekstu_wynik_koncowy();

};


void Menu::zmien_kolor_tekstu_poziomy_trudnosci(){
    switch(opcje_poziom_trudnosci){
        case 2:
        text_easy.setFillColor(sf::Color::Red);
        text_medium.setFillColor(sf::Color::Blue);
        text_hard.setFillColor(sf::Color::Blue);
        break;
        case 1:
        text_easy.setFillColor(sf::Color::Blue);
        text_medium.setFillColor(sf::Color::Red);
        text_hard.setFillColor(sf::Color::Blue);
        break;
        case 0:
        text_easy.setFillColor(sf::Color::Blue);
        text_medium.setFillColor(sf::Color::Blue);
        text_hard.setFillColor(sf::Color::Red);
        break;
    }
}

void Menu::zmien_kolor_tekstu_wynik_koncowy(){
    switch(opcje_ekran_po_grze){
        case 0:
        text_nowa_gra.setFillColor(sf::Color::Red);
        text_poziomy_trudnosci.setFillColor(sf::Color::Blue);
        break;
        case 1:
        text_nowa_gra.setFillColor(sf::Color::Blue);
        text_poziomy_trudnosci.setFillColor(sf::Color::Red);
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

    sf::Text text_poziomy_trudnosci(font, "Poziomy Trudnosci", 48);
    text_poziomy_trudnosci.setFillColor(sf::Color::Blue);
    sf::FloatRect poziomy_trudnosci_bounds = text_poziomy_trudnosci.getLocalBounds();
    text_poziomy_trudnosci.setOrigin({poziomy_trudnosci_bounds.size.x / 2.f, poziomy_trudnosci_bounds.size.y / 2.f});
    text_poziomy_trudnosci.setPosition({800/2, 600/2 + 100});




    enum class GameState { Menu, Playing, Scores, Exiting };
    Menu menu(text_easy, text_medium, text_hard, text_wynik, text_nowa_gra, text_poziomy_trudnosci);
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
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.opcje_poziom_trudnosci == 2 && currentState == GameState::Menu)
                    {
                        currentState = GameState::Playing;
                        game.SetPilka_difficulty(0);
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.opcje_poziom_trudnosci == 1 && currentState == GameState::Menu)
                    {
                        currentState = GameState::Playing;
                        game.SetPilka_difficulty(1);
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.opcje_poziom_trudnosci == 0 && currentState == GameState::Menu)
                    {
                        currentState = GameState::Playing;
                        game.SetPilka_difficulty(2);
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.opcje_ekran_po_grze == 0 && currentState == GameState::Scores)
                    {
                        currentState = GameState::Playing;
                        game.reset_pilka_paletka();
                        game.reset_bloki();
                        
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.opcje_ekran_po_grze == 1 && currentState == GameState::Scores)
                    {
                        currentState = GameState::Menu;
                        game.reset_pilka_paletka();
                        game.reset_bloki();
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = GameState::Exiting;
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up  && currentState == GameState::Menu)
                    {
                        if(menu.opcje_poziom_trudnosci !=2)
                        {
                            menu.opcje_poziom_trudnosci++;
                            std::cout << menu.opcje_poziom_trudnosci << '\n';
                        }
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Down && currentState == GameState::Menu)
                    {
                        if(menu.opcje_poziom_trudnosci !=0)
                        {
                            menu.opcje_poziom_trudnosci--;
                            std::cout << menu.opcje_poziom_trudnosci << '\n';
                        }
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up && currentState == GameState::Scores)
                    {
                        if(menu.opcje_ekran_po_grze !=0)
                        {
                            menu.opcje_ekran_po_grze--;
                        }
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Down && currentState == GameState::Scores)
                    {
                        if(menu.opcje_ekran_po_grze !=1)
                        {
                            menu.opcje_ekran_po_grze++;
                        }
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::P && currentState == GameState::Playing)
                    {
                        std::cout << "Wcisnieto P" << std::endl;
                        game.zapisz_gre();
                        game.wczytaj_zapisaną_gre();
                        
                    }
                    

                }
        }
            
            window.clear();
            if(currentState == GameState::Menu)
            {
                menu.zmien_kolor_tekstu_poziomy_trudnosci();
                menu.draw_poziomy_trudnosci(window);
            }
            if(currentState == GameState::Scores){
                menu.zmien_kolor_tekstu_wynik_koncowy();
                menu.draw_wyniki(window, game.policz_punkty());
            }
            if(currentState == GameState::Playing)
            {
                
                int status_gry = game.update(dt);
                game.render(window); 
                if(status_gry == 1){                      
                    std::cout << "MISS! KONIEC GRY\n"; 
                    std::cout << "Zniszczyles: " << game.policz_punkty() << " Blokow"<< std::endl; 
                    currentState = GameState::Scores;
                }
                if(status_gry == 2){                      
                    std::cout << "Wygrales! Zniszczono wszystkie bloki!\n"; 
                    std::cout << "Zniszczyles: " << game.policz_punkty() << " Blokow"<< std::endl; 
                    currentState = GameState::Scores;
                }
            }
            if(currentState == GameState::Exiting){
                window.close();
            }
            
            window.display();
        
        }

        
}