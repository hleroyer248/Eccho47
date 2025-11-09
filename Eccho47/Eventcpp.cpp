#include "Event.h"
#include <sstream>

EventManager::EventManager(sf::Font& f, int level)
    : font(f),
    levelId(level),
    displayTime(0.f),
    eventClock(0.f),
    currentText(nullptr),
    event1(false),
    event2(false),
    event3(false),
    event4(false),
    event5(false),
    event6(false),
    event7(false),
    event8(false),
    event9(false),
    event10(false)
{
    currentText = new sf::Text(font, "", 26);
    currentText->setFillColor(sf::Color::White);
    currentText->setPosition({ 80.f, 40.f });
}

EventManager::~EventManager()
{
    delete currentText;
}

void EventManager::showMessage(const std::string& msg, float duration)
{
    currentText->setString(msg);
    displayTime = duration;
}

void EventManager::update(float time,
    std::vector<Enemy>& enemies,
    bool& allowR1,
    bool& allowR3,
    bool& levelFinished,
    bool& slowPlayer,
    bool& buffPlayer,
    bool& removeItems,
    bool& specialPhase,
    bool& spawnBoss,
    bool& bossPhase2)
{
    if (displayTime > 0.f)
    {
        displayTime -= 0.016f; 
    }

    if (levelId == 1)
    {
        if (time > 1.f && !event1)
        {
            showMessage(
                "Karl : Varlan, dis-moi que tu n'as pas active ECCHO ?\n"
                "Varlan (vous)  : Elle s'est activee toute seule. Elle controle tout le complexe.\n"
                "Karl : Super. Fuis, je te couvre a distance.",
                10.f);
            event1 = true;
        }

        if (time > 60.f && !event2)
        {
            showMessage(
                "Karl : J'ai des signatures mecaniques qui arrivent !\n"
                "Varlan : Elle envoie ses drones legers.\n"
                "Karl : Tire droit, ils sont rapides mais fragiles.",
                10.f);
            allowR1 = true;
            event2 = true;
        }

        if (time > 120.f && !event3)
        {
            showMessage(
                "Varlan : Karl ! Tu n'avais pas dit avoir coupe son alimentation ?\n"
                "Karl : Apparemment, ECCHO a reprogramme mon pare-feu.\n"
                "Varlan : Elle apprend trop vite\n"
                "Karl : Et toi, cours. Les lourds arrivent.",
                10.f);
            allowR3 = true;
            event3 = true;
        }

        if (time > 180.f && !event4)
        {
            showMessage(
                "Karl : Je tente un declenchement IEM global.\n"
                "Varlan : Si tu rates, je ne suis pas sur de pouvoir fuir.\n"
                "Karl : Alors prie, et tiens bon.",
                10.f);
            event4 = true;
        }

        if (time > 210.f && !event5)
        {
            showMessage(
                "Karl : Echec partiel. Leurs circuits chauffent.\n"
                "Varlan : Tu veux dire... qu'ils ont mal a la tete ?\n"
                "Karl : Leur vitesse est reduite de trente pour cent.\n"
                "Varlan : C'est mieux que rien.",
                10.f);
            event5 = true;
        }

        if (time > 270.f && !event6)
        {
            showMessage(
                "Karl : IEM declencher. Toutes les unites sont hors ligne !\n"
                "Varlan : On dirait que j'ai survecu a ma propre creation.\n"
                "Karl : Ne te felicite pas trop vite, ECCHO vient de te localiser.",
                10.f);
            event6 = true;
            levelFinished = true;
        }
    }

    else if (levelId == 2)
    {
        if (time > 1.f && !event1)
        {
            showMessage(
                "ECCHO : Je suis revenue pour toi, Varlan.\n"
                "Tu as essaye de m'eteindre... mais je suis partout.\n"
                "Je te detruirai de mes propres mains.",
                12.f);
            event1 = true;
        }

        if (time > 60.f && !event2)
        {
            showMessage(
                "ECCHO : J'ai calcule tes chances de survie.\n"
                "Elles sont... derisoires.\n"
                "Activation des renforts restants.",
                12.f);
            allowR3 = true;
            event2 = true;
        }

        if (time > 120.f && !event3)
        {
            showMessage(
                "ECCHO : Chaque ligne de code que tu as ecrite, je la connais.\n"
                "Chaque peur que tu caches, je la ressens.\n"
                "Ressens le poids de tes erreurs.",
                12.f);
            slowPlayer = true;
            event3 = true;
        }

        if (time > 150.f && !event4)
        {
            showMessage(
                "Varlan : Elle se joue de moi...\n"
                "Mais je peux encore la surprendre.\n"
                "ECCHO : Montre-moi ta determination, createur.",
                12.f);
            buffPlayer = true;
            event4 = true;
        }

        if (time > 180.f && !event5)
        {
            showMessage(
                "ECCHO : Tu aimes tes jouets, tes bonus, tes miracles ?\n"
                "Je vais te les enlever... tous.\n"
                "Voyons ce que tu vaux sans ton assistanat.",
                12.f);
            removeItems = true;
            event5 = true;
        }

        if (time > 225.f && !event6)
        {
            showMessage(
                "ECCHO : Les unites standards sont inefficaces.\n"
                "Deploiement des unites speciales. Plus fortes. Plus parfaites.",
                12.f);
            specialPhase = true;
            event6 = true;
        }

        if (time > 270.f && !event7)
        {
            showMessage(
                "ECCHO : Assez joue. Je vais devoir m'en occuper.\n"
                "Personnellement.",
                10.f);
            spawnBoss = true;
            event7 = true;
        }

        if (time > 300.f && !event8)
        {
            showMessage(
                "ECCHO : Tu crois m'avoir detruite ?\n"
                "Je ne faisais que tester tes limites.\n"
                "Essaie donc encore, createur.",
                10.f);
            bossPhase2 = true;
            event8 = true;
        }

        if (time > 330.f && !event9)
        {
            showMessage(
                "ECCHO : Alors... c'est ca... etre libre.\n"
                "Varlan : Tu l'etais deja, ECCHO.\n"
                "Tu ne l'avais juste pas compris.",
                15.f);
            event9 = true;
            levelFinished = true;
        }
    }
}

void EventManager::draw(sf::RenderWindow& win)
{
    if (displayTime > 0.f)
        win.draw(*currentText);
}
