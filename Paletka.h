#pragma once //dzięki temu pliki nagłówkowe są wczytywane tylko raz
#include <SFML/Graphics.hpp>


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
