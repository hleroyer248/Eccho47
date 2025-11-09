#include "Level.h"
#include <sstream>
#include <random>
#include <cmath>

static bool rectOverlap(const sf::FloatRect& a, const sf::FloatRect& b)
{
    float ax = a.position.x;
    float ay = a.position.y;
    float aw = a.size.x;
    float ah = a.size.y;
    float bx = b.position.x;
    float by = b.position.y;
    float bw = b.size.x;
    float bh = b.size.y;
    return ax < bx + bw && ax + aw > bx && ay < by + bh && ay + ah > by;
}

Level::Level(sf::RenderWindow& win, int id, sf::Font& f)
    : window(win),
    levelId(id),
    font(f),
    player(),
    spawner(),
    map(),
    eventManager(f, id),
    storyText(nullptr),
    timerText(nullptr),
    pickupText(nullptr),
    storyTimer(4.f),
    levelTimer(0.f),
    freezeTimer(0.f),
    doubleDamageTimer(0.f),
    pickupTimer(0.f),
    freezeActive(false),
    doubleDamageActive(false),
    levelFinished(false),
    allowR1(false),
    allowR3(false),
    slowPlayer(false),
    slowTimer(0.f),
    buffPlayer(false),
    removeItems(false),
    specialPhase(false),
    spawnBoss(false),
    bossPhase2(false),
    bossSpawnedOnce(false),
    bossShootTimer(0.f),
    enemyExtraHP(0),
    enemySpeedMult(1.f),
    spawnRateFactor(1.f),
    spawnersStopped(false)
{
    player.setWindow(&window);
    map.buildLevel(id);
    spawner.init(map);

    storyText = new sf::Text(font, "You are a young scientist. Your AI turned against you. Escape and survive.", 28);
    storyText->setFillColor(sf::Color::White);
    storyText->setPosition({ 80.f, 60.f });

    timerText = new sf::Text(font, "300", 24);
    timerText->setFillColor(sf::Color::White);
    timerText->setPosition({ 20.f, 20.f });

    pickupText = new sf::Text(font, "", 22);
    pickupText->setFillColor(sf::Color::Yellow);
    pickupText->setPosition({ window.getSize().x - 300.f, 30.f });

    hpBarBack.setSize({ 150.f, 20.f });
    hpBarBack.setFillColor(sf::Color(80, 0, 0));
    hpBarBack.setPosition({ 20.f, 50.f });

    hpBarFront.setSize({ 150.f, 20.f });
    hpBarFront.setFillColor(sf::Color::Green);
    hpBarFront.setPosition({ 20.f, 50.f });

    legendBackground.setSize({ 420.f, 160.f });
    legendBackground.setFillColor(sf::Color(0, 0, 0, 120));
    legendBackground.setPosition({ 20.f, (float)window.getSize().y - 200.f });

    sf::CircleShape* tri = new sf::CircleShape(12.f, 3);
    tri->setFillColor(sf::Color::Red);
    tri->setOrigin({ 12.f, 12.f });
    tri->setPosition({ 40.f, (float)window.getSize().y - 170.f });
    legendShapes.push_back(tri);
    sf::Text* leg1 = new sf::Text(font, "= Unite legere (bonus de vitesse)", 18);
    leg1->setFillColor(sf::Color::White);
    leg1->setPosition({ 70.f, (float)window.getSize().y - 180.f });
    legendLabels.push_back(leg1);

    sf::RectangleShape* sq = new sf::RectangleShape({ 24.f, 24.f });
    sq->setFillColor(sf::Color::Red);
    sq->setOrigin({ 12.f, 12.f });
    sq->setPosition({ 40.f, (float)window.getSize().y - 140.f });
    legendShapes.push_back(sq);
    sf::Text* leg2 = new sf::Text(font, "= Unite standard (equilibree)", 18);
    leg2->setFillColor(sf::Color::White);
    leg2->setPosition({ 70.f, (float)window.getSize().y - 150.f });
    legendLabels.push_back(leg2);

    sf::CircleShape* cir = new sf::CircleShape(12.f);
    cir->setFillColor(sf::Color(180, 0, 0));
    cir->setOrigin({ 12.f, 12.f });
    cir->setPosition({ 40.f, (float)window.getSize().y - 110.f });
    legendShapes.push_back(cir);
    sf::Text* leg3 = new sf::Text(font, "= Unite lourde (bonus de resistance)", 18);
    leg3->setFillColor(sf::Color::White);
    leg3->setPosition({ 70.f, (float)window.getSize().y - 120.f });
    legendLabels.push_back(leg3);

    sf::CircleShape* pent = new sf::CircleShape(14.f, 5);
    pent->setFillColor(sf::Color(120, 0, 180));
    pent->setOrigin({ 14.f, 14.f });
    pent->setPosition({ 40.f, (float)window.getSize().y - 80.f });
    legendShapes.push_back(pent);
    sf::Text* leg4 = new sf::Text(font, "= E.C.C.H.O. (boss final)", 18);
    leg4->setFillColor(sf::Color::White);
    leg4->setPosition({ 70.f, (float)window.getSize().y - 90.f });
    legendLabels.push_back(leg4);
}

Level::~Level()
{
    delete storyText;
    delete timerText;
    delete pickupText;
    for (auto* s : legendShapes) delete s;
    for (auto* t : legendLabels) delete t;
}

void Level::handleEvent(const sf::Event& event)
{
    if (const auto* m = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (m->button == sf::Mouse::Button::Left)
        {
            sf::Vector2f target((float)m->position.x, (float)m->position.y);
            player.handleShoot(bullets, target, doubleDamageActive);
        }
    }
}

void Level::update(float dt)
{
    storyTimer -= dt;
    if (storyTimer < 0.f) storyTimer = 0.f;
    levelTimer += dt;

    if (pickupTimer > 0.f) pickupTimer -= dt;

    eventManager.update(levelTimer,
        enemies,
        allowR1,
        allowR3,
        levelFinished,
        slowPlayer,
        buffPlayer,
        removeItems,
        specialPhase,
        spawnBoss,
        bossPhase2);

    if (removeItems)
    {
        for (auto& it : items) it.destroy();
        items.clear();
        removeItems = false;
    }

    if (slowPlayer)
    {
        slowTimer = 30.f;
        slowPlayer = false;
    }

    if (slowTimer > 0.f)
    {
        slowTimer -= dt;
        player.setSpeedMultiplier(0.7f);
    }
    else
    {
        player.setSpeedMultiplier(1.f);
    }

    if (buffPlayer)
    {
        player.setFireRateMultiplier(1.5f);
        player.setSpeedMultiplier(1.2f);
        buffPlayer = false;
    }

    if (specialPhase)
    {
        spawnRateFactor = 95.f / 55.f;
        enemyExtraHP = 2;
        enemySpeedMult = 1.f;
        specialPhase = false;
    }

    if (freezeActive)
    {
        freezeTimer -= dt;
        if (freezeTimer <= 0.f)
        {
            freezeActive = false;
            player.setFreeze(false);
        }
    }

    if (doubleDamageActive)
    {
        doubleDamageTimer -= dt;
        if (doubleDamageTimer <= 0.f)
        {
            doubleDamageActive = false;
            player.setFireRateMultiplier(1.f);
        }
    }

    if (!levelFinished && !spawnersStopped)
        spawner.update(dt, enemies, allowR1, allowR3, enemyExtraHP, enemySpeedMult, spawnRateFactor);

    player.update(dt);

    for (auto& e : enemies)
        e.update(dt, player.getPosition(), freezeActive);

    for (auto& b : bullets)
        if (b.isAlive()) b.update(dt);

    for (auto& eb : enemyBullets)
        if (eb.isAlive()) eb.update(dt);

    for (auto& e : enemies)
    {
        if (e.isAlive() && rectOverlap(e.getBounds(), player.getBounds()))
        {
            player.takeDamage(1);
        }
    }

    for (auto& b : bullets)
    {
        if (!b.isAlive()) continue;
        for (auto& e : enemies)
        {
            if (!e.isAlive()) continue;
            if (rectOverlap(b.getBounds(), e.getBounds()))
            {
                e.takeDamage(b.getDamage());
                if (!e.isAlive())
                {
                    if (levelId == 2 && e.getType() == EnemyType::Robot4 && !bossSpawnedOnce)
                    {
                        bossSpawnedOnce = true;
                        bossPhase2 = true;
                        spawnBoss = true;
                    }
                    else if (levelId == 2 && e.getType() == EnemyType::Robot4 && bossSpawnedOnce)
                    {
                        levelFinished = true;
                    }
                    spawnItemForEnemy(e);
                }
                b.setAlive(false);
                break;
            }
        }
    }

    for (auto& eb : enemyBullets)
    {
        if (!eb.isAlive()) continue;
        if (rectOverlap(eb.getBounds(), player.getBounds()))
        {
            player.takeDamage(1);
            eb.setAlive(false);
        }
    }

    for (auto& it : items)
    {
        if (it.isAlive() && rectOverlap(it.getBounds(), player.getBounds()))
        {
            applyItem(it.getType());
            it.destroy();
        }
    }

    if (spawnBoss)
    {
        spawnBoss = false;

        for (auto& e : enemies) e.takeDamage(9999);
        enemies.clear();

        allowR1 = false;
        allowR3 = false;
        spawnRateFactor = 0.f;
        enemyExtraHP = 0;
        enemySpeedMult = 1.f;
        spawnersStopped = true;

        Enemy boss;
        boss.setType(EnemyType::Robot4);
        boss.setPosition({ window.getSize().x * 0.5f, window.getSize().y * 0.5f });
        if (bossPhase2)
        {
            boss.addHP(15);
            boss.setSpeed(boss.getSpeed() * 1.5f);
        }
        enemies.push_back(boss);
        bossShootTimer = 0.f;
    }

    if (bossPhase2)
    {
        bossShootTimer -= dt;
        if (bossShootTimer <= 0.f)
        {
            bossShootTimer = 1.2f;
            for (auto& e : enemies)
            {
                if (e.isAlive() && e.getType() == EnemyType::Robot4)
                {
                    EnemyBullet eb;
                    eb.init(e.getPosition(), player.getPosition(), 1);
                    enemyBullets.push_back(eb);
                }
            }
        }
    }

    std::vector<Enemy> keepE;
    for (auto& e : enemies) if (e.isAlive()) keepE.push_back(e);
    enemies.swap(keepE);

    std::vector<Bullet> keepB;
    for (auto& b : bullets) if (b.isAlive()) keepB.push_back(b);
    bullets.swap(keepB);

    std::vector<EnemyBullet> keepEB;
    for (auto& eb : enemyBullets) if (eb.isAlive()) keepEB.push_back(eb);
    enemyBullets.swap(keepEB);

    std::vector<Item> keepI;
    for (auto& it : items) if (it.isAlive()) keepI.push_back(it);
    items.swap(keepI);

    float remaining = 300.f - levelTimer;
    if (remaining < 0.f) remaining = 0.f;
    std::stringstream ss;
    ss << (int)remaining;
    timerText->setString(ss.str());

    updateHealthBar();
}

void Level::updateHealthBar()
{
    float ratio = (float)player.getHP() / 3.f;
    if (ratio < 0.f) ratio = 0.f;
    float fullWidth = 150.f;
    hpBarFront.setSize({ fullWidth * ratio, 20.f });
    if (ratio > 0.6f)
        hpBarFront.setFillColor(sf::Color::Green);
    else if (ratio > 0.3f)
        hpBarFront.setFillColor(sf::Color::Yellow);
    else
        hpBarFront.setFillColor(sf::Color::Red);
}

void Level::draw(sf::RenderWindow& win)
{
    for (auto& e : enemies) e.draw(win);
    for (auto& it : items) it.draw(win);
    for (auto& b : bullets) b.draw(win);
    for (auto& eb : enemyBullets) eb.draw(win);
    player.draw(win);

    win.draw(hpBarBack);
    win.draw(hpBarFront);
    win.draw(*timerText);

    if (pickupTimer > 0.f) win.draw(*pickupText);
    if (storyTimer > 0.f) win.draw(*storyText);

    eventManager.draw(win);

    win.draw(legendBackground);
    for (auto* s : legendShapes) win.draw(*s);
    for (auto* t : legendLabels) win.draw(*t);
}

bool Level::isFinished() const
{
    return levelFinished;
}

bool Level::isPlayerDead() const
{
    return player.getHP() <= 0;
}

void Level::spawnItemForEnemy(const Enemy& e)
{
    bool drop = false;
    bool forceDrop = (e.getType() == EnemyType::Robot3);

    if (forceDrop)
    {
        drop = true;
    }
    else
    {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_int_distribution<int> d(1, 100);
        int r = d(gen);
        if (r <= 15) drop = true;
    }

    if (!drop) return;

    sf::Vector2f pos = e.getBounds().position;

    static std::random_device rd2;
    static std::mt19937 gen2(rd2());
    std::uniform_int_distribution<int> d2(1, 30);
    int rare = d2(gen2);

    Item item;
    if (rare == 1)
    {
        item.create(ItemType::Nuke, pos);
    }
    else
    {
        std::uniform_int_distribution<int> d3(1, 3);
        int choose = d3(gen2);
        if (choose == 1) item.create(ItemType::Heal, pos);
        else if (choose == 2) item.create(ItemType::Freeze, pos);
        else item.create(ItemType::DoubleDamage, pos);
    }

    items.push_back(item);
}

void Level::applyItem(ItemType t)
{
    if (t == ItemType::Heal)
    {
        player.heal(1);
        pickupText->setString("+1 Life");
    }
    else if (t == ItemType::Freeze)
    {
        freezeActive = true;
        freezeTimer = 5.f;
        player.setFreeze(true);
        pickupText->setString("Freeze all enemies");
    }
    else if (t == ItemType::DoubleDamage)
    {
        doubleDamageActive = true;
        doubleDamageTimer = 7.f;
        player.setFireRateMultiplier(2.f);
        pickupText->setString("Rapid fire activated");
    }
    else if (t == ItemType::Nuke)
    {
        killAllRobots();
        pickupText->setString("Nuke! All enemies destroyed");
    }

    pickupTimer = 3.f;
}

void Level::killAllRobots()
{
    for (auto& e : enemies)
    {
        e.takeDamage(9999);
    }
}
