#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include "Menu.h"
#include "Game.h"
#include <stdlib.h>

int main()
{
    const float WIDTH = 800.f;
    const float HEIGHT = 600.f;
    sf::RenderWindow window(sf::VideoMode({800u, 600u}), "Arcanoid");
    window.setFramerateLimit(60);
    sf::Font font;
    if (!font.openFromFile("czcionka_arcanoid.ttf"))
    {
        std::cout << "Nie udalo sie wczytac czcionki" << std::endl;
        return 1;
    }

    

    enum class GameState { Menu, Playing, Exiting, Pauza, Wygrana, Przegrana };
    Menu menu(font, WIDTH, HEIGHT); //załaduje teksty
    GameState currentState = GameState::Menu;
    Game game(WIDTH, HEIGHT); // Załaduje pilke, paletkę, bloki, zapis gry
    sf::Clock clock;
    bool czy_klinieto_zapisz_gre = false;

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
                        menu.set_aktualny_poziom_trudnosci(0);
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.opcje_menu == 1 && currentState == GameState::Menu)
                    {
                        currentState = GameState::Playing;
                        game.SetPilka_difficulty(1);
                        menu.set_aktualny_poziom_trudnosci(1);
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.opcje_menu == 0 && currentState == GameState::Menu)
                    {
                        currentState = GameState::Playing;
                        game.SetPilka_difficulty(2);
                        menu.set_aktualny_poziom_trudnosci(2);
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.opcje_menu == 3 && currentState == GameState::Menu)
                    {
                        if(game.wczytaj_zapisana_gre()){
                            if(game.get_vx_pilki() == std::abs(120) && game.get_vy_pilki() == std::abs(120)) game.SetPilka_difficulty(0); //musze zmieniamy poziom trudnosci zeby zgadzal sie napis
                            else if(game.get_vx_pilki() == std::abs(240) && game.get_vy_pilki() == std::abs(240)) game.SetPilka_difficulty(1); //wyswietlajacy EASY/MEDIUM/HARD
                            else if(game.get_vx_pilki() == std::abs(360) && game.get_vy_pilki() == std::abs(360)) game.SetPilka_difficulty(2);
                            currentState = GameState::Playing;
                        }
                        else {std::cout << "Nie udalo sie wczytaj gry!" << std::endl;}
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
                            if(!game.stworz_plik()){
                                std::cout << "Nie udalo sie stworzyc pliku!" << std::endl;
                            };
                            std::cout << "Zapisano gre." << std::endl;
                            czy_klinieto_zapisz_gre = true;
                            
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
                        }
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Down && currentState == GameState::Menu)
                    {
                        if(menu.opcje_menu !=0)
                        {
                            menu.opcje_menu--;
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
                            // Po zapauzowaniu gry nie powinien się jeszcze pojawiac tekst ze zapisano gre, wiec resetujemy zmienna
                            czy_klinieto_zapisz_gre = false; 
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
                menu.draw_poziom_trudnosci(window, game.get_vx_pilki(), game.get_vy_pilki());
            }
            if(currentState == GameState::Wygrana){
                menu.zmien_kolor_tekstu_przegrana_wygrana();
                menu.draw_po_wygranej(window, game.policz_punkty());
                menu.draw_poziom_trudnosci(window, game.get_vx_pilki(), game.get_vy_pilki());
            }
            if(currentState == GameState::Pauza){
                game.render(window);
                menu.zmien_kolor_tekstu_pauza();
                menu.draw_w_trakcie_pauzy(window, game.policz_punkty());
                if(czy_klinieto_zapisz_gre) menu.draw_zapisano_gre(window);
                menu.draw_poziom_trudnosci(window, game.get_vx_pilki(), game.get_vy_pilki());

            }
            
            if(currentState == GameState::Playing)
            {
                
                int status_gry = game.update(dt);
                game.render(window); 
                menu.draw_trakcie_gry(window);
                menu.draw_poziom_trudnosci(window, game.get_vx_pilki(), game.get_vy_pilki());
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