
#include <SFML/Graphics.hpp>
// #include "Paletka.h"
// #include "bloki.h" // nie trzeba dołączać tych plików bo są one już dołączone do w pliku GameState.h
// #include "Pilka.h"
#include "Zapis_gry.h"

class Game{
    private:
    const float WIDTH;
    const float HEIGHT;
    float PREDKOSC_X;
    float PREDKOSC_Y;
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;  // (640 - 5 * 2) / 6 = 105
    
    
    Paletka m_paletka;
    Pilka m_pilka;
    sf::Clock m_deltaClock; 
    std::vector<Stone> m_bloki;
    Zapis_gry stan_gry;
    sf::Vector2f rozmiar_bloku;

    public:
    Game(float SWIDTH, float SHEIGHT);
    void render(sf::RenderTarget& target);
    int update(sf::Time sekundy);
    void SetPilka_difficulty(int number){
        m_pilka.setDifficulty(number);
    }
    int policz_punkty();
    void reset_pilka_paletka();
    void reset_bloki();
    void zapisz_gre(){stan_gry.capture(m_paletka, m_pilka, m_bloki);};
    bool stworz_plik(){ return stan_gry.saveToFile("zapis_gry.txt");};
    bool wczytaj_zapisana_gre(){return stan_gry.load_from_file("zapis_gry.txt", m_pilka, m_paletka, m_bloki, rozmiar_bloku);};
    float get_vx_pilki(){ return m_pilka.getVx();};
    float get_vy_pilki(){ return m_pilka.getVy();};

};



Game::Game(float SWIDTH, float SHEIGHT) 
: WIDTH(SWIDTH), HEIGHT(SHEIGHT), m_paletka(Paletka(SWIDTH/2, 500.f, 100.f, 20.f, 500.f, WIDTH)), m_pilka(Pilka(320.f, 250.f, 8.f)),
 rozmiar_bloku(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y){
    reset_bloki();
}


    void Game::render(sf::RenderTarget& target){
    
        for(const Stone& blok : m_bloki){
                blok.draw(target);
            }
        m_paletka.narysuj(target);
        m_pilka.narysuj(target);
    }

int Game::update(sf::Time dt){
    float sekundy = dt.asSeconds();

    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)){
        m_paletka.moveLeft(sekundy);
        }
    else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)){
        m_paletka.moveRight(sekundy);
    }


    m_pilka.move(sekundy);
    m_paletka.clampToBounds();
    
    if(m_pilka.collidePaddle(m_paletka)){         // odbicie paletką
        std::cout << "HIT PADDLE!" << std::endl;
    }
    //odbicie pilki od sciany
    m_pilka.collideWalls(WIDTH, HEIGHT);

    // koniec gry
    if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT) { 
        return 1;
    }
    bool czy_bloki_znisczone = true;
    for(Stone& blok : m_bloki){
    if(!blok.isDestroyed()){
        czy_bloki_znisczone = false;
    }
    }
    if(czy_bloki_znisczone == true){
        return 2;
    }

        
        

            // sprawdzanie odbic pilki z blokami
    for(int w = 0; w < m_bloki.size(); w++){
        int wiersz = w / ILOSC_KOLUMN;
        int kolumna = w % ILOSC_KOLUMN;
        float szerokosc_bloku = m_bloki[w].GetSizeX();
        float wysokosc_bloku = m_bloki[w].GetSizeY();
        float radius = m_pilka.getRadius();
        float Y = m_pilka.getY();
        float X = m_pilka.getX();
        

            sf::Vector2f pos = m_bloki[w].getPosition();


           // uderzenie pilki od dolu
            if(Y - radius < pos.y + wysokosc_bloku && Y + radius > pos.y + wysokosc_bloku 
               && X + radius > pos.x && X - radius < pos.x + szerokosc_bloku && !m_bloki[w].isDestroyed() && m_pilka.getVy() < 0){
                m_bloki[w].trafienie();
                m_pilka.BounceY();
                continue;
            }
            //uderzenie pilki od góry 
            else if(Y + radius > pos.y && Y - radius < pos.y 
                && X + radius > pos.x && X - radius < pos.x + szerokosc_bloku  && !m_bloki[w].isDestroyed() && m_pilka.getVy() > 0){
                    m_bloki[w].trafienie();
                    m_pilka.BounceY();
                    continue;
                }
                //uderzenie pilki od boku z prawej lub lewej gdy pilka znajduje wewnątrz(nie jest ani powyżej ani poniżej) bloku
            else if(Y + radius > pos.y && Y + radius < pos.y + wysokosc_bloku
                    && Y - radius > pos.y && Y - radius < pos.y + wysokosc_bloku
                    && ((X + radius > pos.x && X - radius < pos.x) || (X - radius < pos.x && X + radius > pos.x))  && !m_bloki[w].isDestroyed() ){
                        m_bloki[w].trafienie();
                        m_pilka.BounceX();
            }
        }
    return 0;
}

int Game::policz_punkty(){
    int punkty = 0; 
    for(Stone& blok : m_bloki){
            if(blok.isDestroyed()){
                punkty++;
            }
        }
    return punkty;
}

    

void Game::reset_pilka_paletka(){
    m_pilka.reset_pilka(320.f, 250.f);
    m_paletka.reset_paletka(320.f, 500.f);
}

void Game::reset_bloki(){
    m_bloki.clear(); //usuwa bloki z poprzedniej gry

    // Tworzenie bloków w wektorze 
    for(int w = 0; w < ILOSC_WIERSZY; w++){
        for(int k = 0; k < ILOSC_KOLUMN; k++){
            sf::Vector2f pos((2.f + ROZMIAR_BLOKU_X) * k, 50 + (2 + ROZMIAR_BLOKU_Y) * w);
            int L = (w < 1) ? 3 : (w < 3) ? 2 : 1;
            m_bloki.emplace_back(pos, rozmiar_bloku, L);   
        }
    }  
}