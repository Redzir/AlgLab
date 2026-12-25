#include <iostream>
#include <fstream>
#include <string>

struct {
    int population = 100;
    int food = 2800;
    int space = 1000;
    int foodEatCount = 0;
    int usingSpace = 0;

    const int HUMAN_FOOD_NEED = 20;
    const int MAX_HUMAN_SPACE = 10;
    const int SEED_FOOD_NEED = 5;
} city;

struct {
    int number = 0;
    int foodGet = 0;
    int ratEat = 0;
    int die = 0;
    int newPeople = 0;
    int foodOnSpace = 0;
    int spacePrice = 0;

    bool isFail = false;
    bool isPlague = false;

    const int MAX_NUMBER = 10;
    const int MAX_DIE_NUMBER = 45;
    const int PLAGUE_CHANCE = 15;
} gameRound;

float diePercent;
bool isPlay = true;

void final() {
    float p = diePercent / gameRound.MAX_NUMBER;
    float l = static_cast<float>(city.space) / city.population;

    if (p > 33 && l < 7) {
        std::cout<<"Из-за вашей некомпетентости в управлении, народ устроил бунт и изгнал вас из города. Теперь вы вынуждены влачить жалкое существование в изгнании\n";
    }
    else if (p > 10 && l < 9) {
        std::cout << "Вы правили железной рукой, подобно Нерону и Ивану Грозному. Народ вздохнул с облегчением, и никто больше не желает видеть вас правителем\n";
    }
    else if (p > 3 && l < 10) {
        std::cout << "Вы справились вполне неплохо, у вас, конечно, есть недоброжелатели, но многие хотели бы увидеть вас во главе города снова\n";
    }
    else {
        std::cout << "Фантастика! Карл Великий, Дизраэли и Джефферсон вместе не справились бы лучше\n";
    }
    isPlay = false;
}

void nextRound() { 
    gameRound.isPlague = false;

    gameRound.spacePrice = rand() % 10 + 17;

    gameRound.foodOnSpace = rand() % 6 + 1;
    gameRound.foodGet = city.usingSpace * gameRound.foodOnSpace;

    city.food += gameRound.foodGet;

    gameRound.ratEat = city.food * (rand() % 8 / 100);

    city.food -= gameRound.ratEat;

    gameRound.die = city.population - city.foodEatCount / 20;

    if (gameRound.die<0) {   
        gameRound.die = 0;
    }
    
    diePercent += gameRound.die / city.population;
    if (gameRound.die / city.population * 100 > gameRound.MAX_DIE_NUMBER) {
        std::cout << "Из-за вашей некомпетентости в управлении, народ устроил бунт и изгнал вас из города. Теперь вы вынуждены влачить жалкое существование в изгнании\n";
        isPlay = false;
        return;
    }
    city.population -= gameRound.die;

    city.food -= city.population * city.HUMAN_FOOD_NEED;

    gameRound.newPeople = gameRound.die / 2 + (5 - gameRound.foodOnSpace) * city.food / 600 + 1;

    if (gameRound.newPeople < 0) {
        gameRound.newPeople = 0;
    }
    else if (gameRound.newPeople > 50) {
        gameRound.newPeople = 50;
    }

    city.population += gameRound.newPeople;

    ++gameRound.number;

    if (gameRound.number == gameRound.MAX_NUMBER) {
        final();
        isPlay = false;
        return;
    }
}

void info() {
    std::cout << "Мой повелитель, соизволь поведать тебе\n";
    std::cout << "\tв году " << gameRound.number << " твоего высочайшего правления\n";
    if (gameRound.die > 0) {
        std::cout << '\t' << gameRound.die << " человек умерли с голоду";
    }
    if (gameRound.newPeople > 0) {
        if (gameRound.die > 0) {
            std::cout << ", и ";
        }
        std::cout << gameRound.newPeople << " человек прибыли в наш великий город";
    }
    if (gameRound.die > 0 || gameRound.newPeople > 0) {
        std::cout << ";\n";
    }
    if (!gameRound.isPlague) {
        std::cout << "\tЭтот год прошёл без чумы;\n";
    }
    else {
        std::cout << "\tЧума уничтожила половину населения;\n";
    }

    std::cout << "\tНаселение города сейчас составляет "<< city.population << " человек;\n";
    std::cout << "\tМы собрали " << gameRound.foodGet << " бушелей пшеницы по " << gameRound.foodOnSpace << " бушелей с акра;\n";

    std::cout << "\tКрысы истребили " << gameRound.ratEat << " бушелей пшеницы, оставив " << city.food << " бушеля в амбарах;\n";

    std::cout << "\tГород сейчас занимает " << city.space << " акров;\n";

    std::cout << "\tОдин акр земли стоит сейчас " << gameRound.spacePrice << " бушель;\n";
}

bool input() {
    std::cout << "Что пожелаешь, повелитель? (для выхода введите exit, для продолжения любую последовательность символов)\n";
    std::string existString;
    std::cin >> existString;
    if (existString == "exit") {
        isPlay = false;
        std::ofstream save("save");
        save.write(reinterpret_cast<const char*>(&diePercent),sizeof(int));
        save.write(reinterpret_cast<const char*>(&gameRound), sizeof(gameRound));
        save.write(reinterpret_cast<const char*>(&city), sizeof(city));
        return true;
    }

    std::cout << "Сколько акров земли повелеваешь купить?\n";
    int spaceBuyCount;
    std::cin >> spaceBuyCount;

    int spaceSellCount = 0;
    if (spaceBuyCount==0) {
        std::cout << "Сколько акров земли повелеваешь продать?\n";
        std::cin >> spaceSellCount;
    }

    std::cout << "Сколько акров земли повелеваешь засеять?\n";
    int spaceSeedCount;
    std::cin >> spaceSeedCount;
    std::cout << "Сколько бушелей пшеницы повелеваешь съесть?\n";
    int foodEatCount;
    std::cin >> foodEatCount;
    

    if (spaceSellCount > city.space ||
        spaceBuyCount * gameRound.spacePrice > city.food || 
        spaceSeedCount > city.population * city.MAX_HUMAN_SPACE || 
        (foodEatCount+ spaceSeedCount*city.SEED_FOOD_NEED > city.food) || 
        city.space < spaceSeedCount) {
        std::cout<<"О, повелитель, пощади нас! У нас только " << city.population << " человек, " << city.food << " бушелей пшеницы и " << city.space << " акров земли!\n";
        return false;
    }
    else {
        city.foodEatCount = foodEatCount;
        city.space += spaceBuyCount;
        city.space -= spaceSellCount;
        city.food -= spaceSeedCount * city.SEED_FOOD_NEED;
        city.usingSpace = spaceSeedCount;
        return true;
    }
}

int main()
{
    std::srand(std::time(0));
    std::setlocale(LC_ALL, "Rus");

    gameRound.spacePrice = rand() % 10 + 17;

    std::ifstream save("save");
    if (save) {
        std::cout << "Вы хотите продолжить игру? (y/n)\n";
        char c;
        std::cin >> c;
        if (c == 'y') {
            save.read(reinterpret_cast<char*>(&diePercent), sizeof(int));
            save.read(reinterpret_cast<char*>(&gameRound), sizeof(gameRound));
            save.read(reinterpret_cast<char*>(&city), sizeof(city));
        }
    }

    while (isPlay) {
        info();
        while (!input());
        nextRound();
    }
}