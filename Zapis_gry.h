
#include <SFML/Graphics.hpp>
#include "Pilka.h"
#include "Paletka.h"
#include "bloki.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <string>

class Zapis_gry {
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
    // int level;
public:
    void capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& bloki){
        blocks_data.clear();
        PaddlePosition.x = paletka.getX();
        PaddlePosition.y = paletka.getY();
        BallPosition.x = pilka.getX();
        BallPosition.y = pilka.getY();
        BallVelocity.x = pilka.getVx();
        BallVelocity.y = pilka.getVy();
        // level = menu.get_aktualny_poziom_trudnosci();

        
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
            return false;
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

        // //zapis poziomu trudnosci, aby wczytac napis jaki poziom trudnosci zostal wybrany
        // file << "LEVEL " << level << "\n";

        file.close();
        return true;
    }
    bool load_from_file(const std::string& filename, Pilka& pilka, Paletka& paletka, std::vector<Stone>& bloki, sf::Vector2f rozmiar_bloku){
        std::ifstream file(filename);
    if (!file.is_open()){
        return false;
    } 

    std::string label; // Zmienna na napisy np "PADDLE"
    
    // wczytywanie paletki
    if (file >> label >> PaddlePosition.x >> PaddlePosition.y) {
        
        paletka.SetPaletkaPosition(PaddlePosition.x, PaddlePosition.y);

    }

    //wczytywanie pilki
    if (file >> label >> BallPosition.x >> BallPosition.y >> BallVelocity.x >> BallVelocity.y) {
        pilka.set_Pilka_Position(BallPosition.x, BallPosition.y);
        pilka.set_Pilka_Velocity(BallVelocity.x, BallVelocity.y);
    }

    //Wczytanie Bloki
    int blocksCount;
    file >> label >> blocksCount;
    
    bloki.clear(); // usuwanie starych danych
    for (int i = 0; i < blocksCount; ++i) {
        float x, y;
        int hp;
        file >> x >> y >> hp;
        sf::Vector2f pozycja(x,y);
        bloki.push_back({pozycja, rozmiar_bloku, hp});

    }

    // if(file >> label){           //wczytuje poziom aby napisać na dole ekranu EASY/MEDIUM/HARD
    //     menu.set_aktualny_poziom_trudnosci(level);
    // }

    file.close();
    return true;
    }
    
    

};
