#pragma once //dzięki temu pliki nagłówkowe są wczytywane tylko raz

#include <SFML/Graphics.hpp>
#include "Paletka.h"
#include <cmath>

class Pilka{
    private:
        float x;
        float y;
        float vx = 0;
        float vy = 0;
        float radius;
        sf::CircleShape shape;
        int level_difficulty = 0;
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
    radius = Sradius;
    shape.setRadius(radius);
    shape.setPosition({x, y});
    shape.setOrigin({radius, radius});
    shape.setFillColor(sf::Color::White);
}

