#include <SFML/Graphics.hpp>
#include <iostream>
#include <array>
#include <vector>
#include <fstream>
#include <cmath>

class Paletka {
private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float predkosc;
    float szerokosc_ekranu;
    sf::RectangleShape shape;
    

public:
    Paletka(float sx, float sy, float sSzerokosc, float sWysokosc,float sPredkosc, float WIDTH);
    void narysuj(sf::RenderTarget &target){
        target.draw(shape);
    }
    void moveRight(float sekundy){
        x = x + predkosc * sekundy;
        shape.setPosition({x, y});
    }
    void moveLeft(float sekundy){
        x = x - predkosc * sekundy;
        shape.setPosition({x, y});
    }
    void clampToBounds(){
        if(x - szerokosc/2 < 0){
            x = szerokosc/2;
            shape.setPosition({x, y});
        };
        if(x + szerokosc/2 > szerokosc_ekranu){
            x = szerokosc_ekranu - szerokosc/2;
            shape.setPosition({x, y});
        };
    }
    float getX() const{
        return x;
    }
    float getY() const{
        return y;
    }
    float getSzerokosc() const{
        return szerokosc;
    }
    float getWysokosc() const{
        return wysokosc;
    }
    void reset_paletka(float sx, float sy){
        x = sx;
        y = sy;
        shape.setPosition({x, y});}
    
        void SetPaletkaPosition(float sx, float sy){
            x = sx;
            y = sy;
            shape.setPosition({x, y});
        }
        
};

Paletka::Paletka(float sx, float sy, float sSzerokosc, float sWysokosc, float sPredkosc, float WIDTH){
    x = sx;
    y = sy;
    predkosc = sPredkosc;
    szerokosc = sSzerokosc;
    wysokosc = sWysokosc;
    szerokosc_ekranu = WIDTH;
    shape.setSize({sSzerokosc, sWysokosc});
    shape.setOrigin({sSzerokosc/2, sWysokosc/2});
    shape.setPosition({sx,sy});
    shape.setFillColor(sf::Color::Blue);

}


class Pilka{
    private:
        float x;
        float y;
        float vx = 0;
        float vy = 0;
        float radius;
        sf::CircleShape shape;
        int level_difficulty;
    public:
        Pilka(float Sx, float Sy, float radius);
        
    void narysuj(sf::RenderTarget& target){
        target.draw(shape); 
    }
    void move(float sekundy){
        x = x + vx * sekundy;
        y = y + vy * sekundy;
        shape.setPosition({x,y});
    }
    void BounceX(){
        vx = -vx;
    }
    void BounceY(){
        vy = -vy;
    }
    void collideWalls(float width, float height){
        if(x - radius <= 0){
            x = radius;
            BounceX();
            shape.setPosition({x, y});
        }
        if(x + radius >= width){
            x = width - radius;
            BounceX();
            shape.setPosition({x, y});
        }
        if(y - radius <= 0){
            y = radius;
            BounceY();
            shape.setPosition({x, y});
        }
    }
    bool collidePaddle(const Paletka& p){
        if(p.getY() - p.getWysokosc()/2 <= (y + radius) && (y - radius) <= (p.getY() - p.getWysokosc()/2)){
            if(x >= p.getX()-p.getSzerokosc()/2 && x <= p.getX() + p.getSzerokosc()/2){
                y = (p.getY() - p.getWysokosc()/2) - radius; 
                shape.setPosition({x, y});
                vy = -std::abs(vy);
                // reset_pilka(320.f, 250.f);
                return true;
            }
            
        }
        return false;
    }
    float getX() const{return x;};

    float getY() const{return y;};

    float getVx() const{return vx;};

    float getVy() const{return vy;};

    float getRadius() const{return radius;};

    void setDifficulty(int S_level_difficulty){
        level_difficulty = S_level_difficulty;
        if(level_difficulty == 0) {vx = 120; vy = 120;}
        if(level_difficulty == 1) {vx = 240; vy = 240;}
        if(level_difficulty == 2) {vx = 360; vy = 360;}
    }
    void reset_pilka(float sx, float sy){
        x = sx;
        y = sy;
        shape.setPosition({x,y});
        setDifficulty(level_difficulty);
        
    }
    void set_Pilka_Velocity(float svx, float svy ){
            vx = svx;
            vy = svy;
        }
    void set_Pilka_Position(float sx, float sy){
        x = sx;
        y = sy;
    }    

};





Pilka::Pilka(float Sx, float Sy, float Sradius){
    x = Sx;
    y = Sy;
    // vx = Svx;
    // vy = Svy;
    radius = Sradius;
    shape.setRadius(radius);
    shape.setPosition({x, y});
    shape.setOrigin({radius, radius});
    shape.setFillColor(sf::Color::White);
}

class Stone : public sf::RectangleShape{
    private:
        int m_punktyZycia;
        bool m_jestZniszczony;
        static const std::array<sf::Color, 4> m_colorLUT; 
    public:
        Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
        : m_punktyZycia(L), m_jestZniszczony(L<=0) {
            this->setPosition(startPos);
            this->setSize(rozmiar);
            this->setOutlineThickness(2.f);
            aktualizujKolor();
            
            
    } 
    void aktualizujKolor(){
        if(m_punktyZycia >= 0){
        this->setFillColor(m_colorLUT[m_punktyZycia]);
        }
    }
    void trafienie(){
        if(m_jestZniszczony == true){    
            return;
        }
        else{
            m_punktyZycia--;
            aktualizujKolor();
            if(m_punktyZycia <= 0 ){
            m_jestZniszczony = true;
            }
        }
        
    }
    
    bool isDestroyed()const{
        return m_jestZniszczony;
    }
    void draw(sf::RenderTarget &target)const{
        if(!isDestroyed()){
            target.draw(*this);
        }
    }

    float GetSizeX(){
        sf::Vector2f size = this->getSize();
        return size.x;
    }
    float GetSizeY(){
        sf::Vector2f size = this->getSize();
        return size.y;
    }

    int getHP() const{ return m_punktyZycia; }
    float get_Position_X() const {return this->getPosition().x;}
    float get_Position_Y() const {return this->getPosition().y;}

    


};

//  const std::array<sf::Color, 4>Stone::m_colorLUT = {
//         sf::Color::Transparent,
//         sf::Color::Red,
//         sf::Color::Yellow,
//         sf::Color::Blue,

//     };


class GameState {
private: 
    struct BlockData {
        float x;
        float y;
        int hp;
    };

    sf::Vector2f PaddlePosition;
    sf::Vector2f BallPosition;
    sf::Vector2f BallVelocity;
    std::vector<BlockData> blocks_data;
public:
    void capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki){
        blocks_data.clear();
        PaddlePosition.x = paletka.getX();
        PaddlePosition.y = paletka.getY();
        BallPosition.x = pilka.getX();
        BallPosition.y = pilka.getY();
        BallVelocity.x = pilka.getVx();
        BallVelocity.y = pilka.getVy();
        
        for(const Stone& blok : bloki){
            BlockData temp_block_data ;
            temp_block_data.x = blok.get_Position_X();
            temp_block_data.y = blok.get_Position_Y();
            temp_block_data.hp = blok.getHP();
            // blocks_data.emplace_back(blok.get_Position_X(), blok.get_Position_Y(), blok.getHP()); nie zadziała bo blocks_data nie ma konstruktora 
            blocks_data.push_back(temp_block_data); //nie potrzebny konstruktor, ale muszę stworzyć strukturę, aby przekopiować dane
        }
    }
    void get_Blocks_HP(){
        for(BlockData& blok : blocks_data){
            std::cout << blok.x << " " << blok.y << std::endl;
        }
    }


    bool saveToFile(const std::string& filename){
        std::ofstream file(filename);
        if (!file.is_open()){
            std::cout << "Nie udalo sie zapisac pliku!" << std::endl;
        }

        // Zapis Paletki
        file << "PADDLE " << PaddlePosition.x << " " << PaddlePosition.y << "\n";

        // Zapis Piłki
        file << "BALL " << BallPosition.x << " " << BallPosition.y << " " 
            << BallVelocity.x << " " << BallVelocity.y << "\n";

        // Zapis liczby bloków
        file << "BLOCKS " << blocks_data.size() << "\n";

        // Zapis bloków
        for (const auto& block : blocks_data) {
            file << block.x << " " << block.y << " " << block.hp << "\n";
        }

        file.close();
        return true;
    }
    bool load_from_file(const std::string& filename, Pilka& pilka, Paletka& paletka, std::vector<Stone>& bloki, sf::Vector2f rozmiar_bloku){
        std::ifstream file(filename);
    if (!file.is_open()) return false;

    std::string label; // Zmienna na napisy pomocnicze (np. "PADDLE")
    
    // 1. Wczytaj Paletkę
    if (file >> label >> PaddlePosition.x >> PaddlePosition.y) {
        
        paletka.SetPaletkaPosition(PaddlePosition.x, PaddlePosition.y);

    }

    // 2. Wczytaj Piłkę
    if (file >> label >> BallPosition.x >> BallPosition.y >> BallVelocity.x >> BallVelocity.y) {
        pilka.set_Pilka_Position(BallPosition.x, BallPosition.y);
        pilka.set_Pilka_Velocity(BallVelocity.x, BallVelocity.y);
    }

    // 3. Wczytaj Bloki
    int blocksCount;
    file >> label >> blocksCount;
    
    bloki.clear(); // Czyścimy stare dane
    for (int i = 0; i < blocksCount; ++i) {
        float x, y;
        int hp;
        file >> x >> y >> hp;
        sf::Vector2f pozycja(x,y);
        bloki.push_back({pozycja, rozmiar_bloku, hp});

    }

    file.close();
    return true;
    }
    
    

};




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
    GameState stan_gry;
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
    // void wczytaj_zapisaną_gre(){stan_gry.get_Blocks_HP();};
    void stworz_plik(){stan_gry.saveToFile("zapis_gry.txt");};
    void wczytaj_zapisana_gre(){stan_gry.load_from_file("zapis_gry.txt", m_pilka, m_paletka, m_bloki, rozmiar_bloku);};
    // sf::Vector2f Get_rozmiar_bloku(){return rozmiar_bloku;};

};



Game::Game(float SWIDTH, float SHEIGHT) 
: WIDTH(SWIDTH), HEIGHT(SHEIGHT), m_paletka(Paletka(320.f, 500.f, 100.f, 20.f, 500.f, WIDTH)), m_pilka(Pilka(320.f, 250.f, 8.f)),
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

           
            if(Y - radius < pos.y + wysokosc_bloku && Y + radius > pos.y + wysokosc_bloku 
               && X + radius > pos.x && X - radius < pos.x + szerokosc_bloku && !m_bloki[w].isDestroyed()){
                m_bloki[w].trafienie();
                m_pilka.BounceY();
                continue;
            }
            else if(Y + radius > pos.y && Y - radius < pos.y 
                && X + radius > pos.x && X - radius < pos.x + szerokosc_bloku  && !m_bloki[w].isDestroyed()){
                    m_bloki[w].trafienie();
                    m_pilka.BounceY();
                    continue;
                }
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

    // sf::Vector2f rozmiar_bloku(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y);
    // Tworzenie bloków w wektorze 
    for(int w = 0; w < ILOSC_WIERSZY; w++){
        for(int k = 0; k < ILOSC_KOLUMN; k++){
            sf::Vector2f pos((2.f + ROZMIAR_BLOKU_X) * k, 50 + (2 + ROZMIAR_BLOKU_Y) * w);
            int L = (w < 1) ? 3 : (w < 3) ? 2 : 1;
            m_bloki.emplace_back(pos, rozmiar_bloku, L);   
        }
    }  
}