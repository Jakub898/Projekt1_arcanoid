#pragma once //dzięki temu pliki nagłówkowe są wczytywane tylko raz
#include <SFML/Graphics.hpp>
#include <array>

class Stone : public sf::RectangleShape{
    private:
        int m_punktyZycia;
        bool m_jestZniszczony;
        static inline const std::array<sf::Color, 4> m_colorLUT = {      // static oznacza że dla wszystkich bloków będzie ta sama tablica kolorów - 1 tablica na całą klase                                      
        sf::Color::Transparent,                                         // inline oznacza że ma powstać tylko jedna kopia tablicy, bez tego po załączeniu pliku .h do main.cpp 
        sf::Color::Red,                                                 // powstałaby druga definicja co jest niedozwolone
        sf::Color::Yellow,
        sf::Color::Blue,

    };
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