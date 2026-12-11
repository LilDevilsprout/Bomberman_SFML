#include "GameManager.h"


GameManager::GameManager(float timer, Player player1, Player player2, std::vector<std::unique_ptr<Wall>> &wallsList, float WINDOW_HEIGHT, float WINDOW_WIDTH) 
    : timer(timer), player1(player1), player2(player2), WINDOW_HEIGHT(WINDOW_HEIGHT), WINDOW_WIDTH(WINDOW_WIDTH), currentState(GameState::onMenu)

{
    ScreenFade::init();

    font.openFromFile("pixel.ttf");
    Titlefont.openFromFile("pixelmania.ttf");

    timerText.setPosition({ (WINDOW_WIDTH / 2) - 25 ,10 });
    timerText.setStyle(sf::Text::Bold);
    timerText.setCharacterSize(50);
    timerText.setFillColor(sf::Color::Black);


    player1ScoreText.setPosition({ WINDOW_WIDTH / 6 ,10 });
    player1ScoreText.setStyle(sf::Text::Bold);
    player1ScoreText.setCharacterSize(50);
    player1ScoreText.setFillColor(sf::Color::Black);

    player2ScoreText.setPosition({ ((WINDOW_WIDTH / 6) * 4.25f) ,10 });
    player2ScoreText.setStyle(sf::Text::Bold);
    player2ScoreText.setCharacterSize(50);
    player2ScoreText.setFillColor(sf::Color::Black);

    for (std::unique_ptr<Wall>& wall : wallsList)
    {
        this->wallsList.push_back(std::move(wall));
    }

#pragma region Menu

    titleText.setString("BOMBER GUYS");
    titleText.setPosition({ (WINDOW_WIDTH / 2) - 620 ,120 });
    titleText.setFont(Titlefont);
    titleText.setStyle(sf::Text::Bold);
    titleText.setCharacterSize(80);
    titleText.setFillColor(sf::Color::Black);

    playText.setString("Play");
    playText.setPosition({ (WINDOW_WIDTH / 2) - 60, (WINDOW_HEIGHT / 2) - 30});
    playText.setStyle(sf::Text::Bold);
    playText.setCharacterSize(50);
    playText.setFillColor(sf::Color::Black);

    playButton.setSize(sf::Vector2f{ 450, 150 });
    playButton.setOrigin({ (playButton.getSize().x / 2), (playButton.getSize().y / 2) });
    playButton.setPosition({ (WINDOW_WIDTH / 2), (WINDOW_HEIGHT / 2) });
    playButton.setFillColor(sf::Color{ 125, 255, 125 });

    quitText.setString("Quit");
    quitText.setPosition({ (WINDOW_WIDTH / 2) - 60, (WINDOW_HEIGHT / 2) + (playButton.getSize().y * 2) - 30 });
    quitText.setStyle(sf::Text::Bold);
    quitText.setCharacterSize(50);
    quitText.setFillColor(sf::Color::Black);

    quitButton.setSize(sf::Vector2f{ 450, 150 });
    quitButton.setOrigin({ (quitButton.getSize().x / 2), (quitButton.getSize().y / 2) });
    quitButton.setPosition({ (WINDOW_WIDTH / 2), (WINDOW_HEIGHT / 2) + (playButton.getSize().y * 2) });
    quitButton.setFillColor(sf::Color{255, 125, 125});


    credits.setString("Made By : Korentin Goyer, Sara Astuti-Aucher, Rudy Ansel");
    credits.setPosition({ (WINDOW_WIDTH / 2) - 320 ,300 });
    credits.setFont(font);
    credits.setCharacterSize(15);
    credits.setFillColor(sf::Color::Black);

#pragma endregion

    scorePath = "score.txt";

    bestScoreText.setPosition({ (WINDOW_WIDTH / 3) * 2.2f, 439 });
    bestScoreText.setStyle(sf::Text::Bold);
    bestScoreText.setCharacterSize(50);
    bestScoreText.setFillColor(sf::Color::Black);
}

void GameManager::Draw(sf::RenderWindow& window, sf::RectangleShape& shape)
{
    shape.setFillColor({ 208, 247, 255, 255 });
    window.clear();

    window.draw(shape);

    window.draw(timerText);
    player1ScoreText.setPosition({ WINDOW_WIDTH / 6 ,20 });
    window.draw(player1ScoreText);
    player2ScoreText.setPosition({ ((WINDOW_WIDTH / 6) * 4.25f) ,20 });
    window.draw(player2ScoreText);

    for (std::unique_ptr<Wall>& wall : wallsList)
    {
        wall->Draw(&window);
    }

    for (std::unique_ptr<Bomb>& bomb : bombsList)
    {
        bomb->Draw(window);
    }

    for (std::unique_ptr<Explosion>& explosion : explosionList)
    {
        explosion->Draw(window, wallsList);
    }

    player1.Draw(&window);
    player2.Draw(&window);

    ScreenFade::draw(window);

    window.display();
}

void GameManager::Update(float deltaTime)
{
    timer -= deltaTime;
    if (timer <= 0.f)
    {
        std::string result;
        if (player1.score > player2.score)
        {
            result = "Player 1 : " + std::to_string(player1.score);
        }
        else if (player2.score > player1.score)
        {
            result = "Player 2 : " + std::to_string(player2.score);
        }
        else
        {
            result = "�galit�";
        }

        filesManager.InputFile(scorePath, result);
        filesManager.SortFile(scorePath);
        bestScoreText.setString("Best Scores : \n" + filesManager.GetStringFile(scorePath));

        currentState = GameState::onResult;
    }
    player1.timer += deltaTime;
    player2.timer += deltaTime;

    ScreenFade::update(deltaTime);

    player1.movingDir = sf::Vector2f{ 0 , 0 };

    if (ScreenFade::_isFinished)
    {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
        {
            player1.movingDir.y = -1.f;
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
        {
            player1.movingDir.y = 1.f;
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        {
            player1.movingDir.x = -1.f;
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        {
            player1.movingDir.x = 1.f;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::E) && (player1.timer > player1.timeUntilBomb))
        {
            std::unique_ptr<Bomb> bomb = std::make_unique<Bomb>(player1.GetPosition() , sf::Vector2f{ 20, 20 }, 20.f);
            bombsList.push_back(std::move(bomb));
            player1.timer = 0.f;
        }
    }


    if (player1.movingDir.x != 0 && player1.movingDir.y != 0)
    {
        float magnitude = std::sqrt(player1.movingDir.x * player1.movingDir.x + player1.movingDir.y * player1.movingDir.y);
        player1.movingDir.x /= magnitude;
        player1.movingDir.y /= magnitude;
    }
    player1.movingDir.x *= player1.speed;
    player1.movingDir.y *= player1.speed;

    player1.DoCollision(wallsList);
    player1.DoExplosionCollision(explosionList);
    player1.MovePlayer(player1.movingDir, deltaTime);
    player1.ClampPlayer({ WINDOW_WIDTH, WINDOW_HEIGHT });

    /////////////////////////////////////////////////////////////

    player2.movingDir = sf::Vector2f{ 0 , 0 };

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::O))
    {
        player2.movingDir.y = -1.f;
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::L))
    {
        player2.movingDir.y = 1.f;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::K))
    {
        player2.movingDir.x = -1.f;
    }
    else if ((sf::Keyboard::isKeyPressed(sf::Keyboard::Key::M)) || (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Semicolon)))
    {
        player2.movingDir.x = 1.f;
    }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::P)  && (player2.timer > player2.timeUntilBomb))
    {
        std::unique_ptr<Bomb> bomb = std::make_unique<Bomb>(player2.GetPosition() , sf::Vector2f{ 20, 20 }, 20.f);
        bombsList.push_back(std::move(bomb));
        player2.timer = 0.f;
    }

    if (player2.movingDir.x != 0 && player2.movingDir.y != 0)
    {
        float magnitude = std::sqrt(player2.movingDir.x * player2.movingDir.x + player2.movingDir.y * player2.movingDir.y);
        player2.movingDir.x /= magnitude;
        player2.movingDir.y /= magnitude;
    }
    player2.movingDir.x *= player2.speed;
    player2.movingDir.y *= player2.speed;

    player2.DoCollision(wallsList);
    player2.DoExplosionCollision(explosionList);
    player2.MovePlayer(player2.movingDir, deltaTime);
    player2.ClampPlayer({ WINDOW_WIDTH, WINDOW_HEIGHT });

    timerText.setString(std::to_string(int(timer)));
    player1ScoreText.setString("Player 1 : " + std::to_string(int(player1.score)));
    player2ScoreText.setString("Player 2 : " + std::to_string(int(player2.score)));



    //Bomb Manager : 

    for(int i = 0 ; i < bombsList.size(); i++)
    {
        bombsList[i]->timer += deltaTime;

        if (bombsList[i]->timer >= bombsList[i]->timeUntilExplode)
        {

            std::unique_ptr<Explosion> explosion = std::make_unique<Explosion>(bombsList[i]->GetPosition() , sf::Vector2f{ 1.f, 50.f }, sf::Vector2f{ 50.f, 1.f }, sf::Vector2f{ -1.f, 50.f }, sf::Vector2f{ 50.f, -1.f });
            explosionList.push_back(std::move(explosion));

            bombsList[i]->~Bomb();

            bombsList.erase(bombsList.begin());
        }
    }

    for (int j = 0; j < explosionList.size(); j++)
    {
        explosionList[j]->timer += deltaTime;
        if (explosionList[j]->timer >= explosionList[j]->timeUntilStopExplosion)
        {
            explosionList[j]->~Explosion();

            explosionList.erase(explosionList.begin());
        }
    }

    if (player1.GetIsAlive() == false)
    {
        player1.SetPosition(sf::Vector2f{ 195, 300 });
        player2.SetPosition(sf::Vector2f{ 1680, 890 });
        player2.score++;
        player1.SetAlive(true);

        for (int i = 0; i < bombsList.size(); i++)
        {
            bombsList[i]->~Bomb();
            bombsList.clear();
        }
        for (int j = 0; j < explosionList.size(); j++)
        {
            explosionList[j]->~Explosion();
            explosionList.clear();
        }

    }else if(player2.GetIsAlive() == false)
    {
        player1.SetPosition(sf::Vector2f{ 195, 300 });
        player2.SetPosition(sf::Vector2f{ 1680, 890 });
        player1.score++;
        player2.SetAlive(true);

        for (int i = 0; i < bombsList.size(); i++)
        {
            bombsList[i]->~Bomb();
            bombsList.clear();
        }

        for (int j = 0; j < explosionList.size(); j++)
        {
            explosionList[j]->~Explosion();
            explosionList.clear();
        }
    }


}

void GameManager::UpdateMenu(float deltaTime, sf::RenderWindow& window, float timer)
{
    ScreenFade::update(deltaTime);

    this->timer = timer;
    player1.score = 0;
    player2.score = 0;

    sf::Vector2f mousePos = sf::Vector2f(sf::Mouse::getPosition(window));

    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
    {
        if (playButton.getGlobalBounds().contains(mousePos))
        {
            player1.SetPosition(sf::Vector2f{ 195, 300 });
            player2.SetPosition(sf::Vector2f{ 1680, 890 });
            ScreenFade::instantInToOut({ 208, 247, 255});
            currentState = GameState::isPlaying;
        }
        else if (quitButton.getGlobalBounds().contains(mousePos))
        {
            window.close();
        }
    }
}

void GameManager::DrawMenu(sf::RenderWindow& window, sf::RectangleShape& shape)
{
    window.clear();

    shape.setFillColor({ 208, 247, 255, 255 });
    window.draw(shape);

    window.draw(credits);
    window.draw(playButton);
    window.draw(quitButton);
    window.draw(playText);
    window.draw(quitText);

    window.draw(titleText);

    ScreenFade::draw(window);

    window.display();
}

void GameManager::Results(sf::RenderWindow& window, float timer)
{
    this->timer = timer;
    
    sf::Vector2f mousePos = sf::Vector2f(sf::Mouse::getPosition(window));

    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
    {
        if (playButton.getGlobalBounds().contains(mousePos))
        {
            player1.SetPosition(sf::Vector2f{ 195, 300 });
            player2.SetPosition(sf::Vector2f{ 1680, 890 });
            player1.score = 0;
            player2.score = 0;
            currentState = GameState::isPlaying;
        }
        else if (quitButton.getGlobalBounds().contains(mousePos))
        {
            window.close();
        }
    }
}

void GameManager::DrawResults(sf::RenderWindow& window, sf::RectangleShape& shape)
{
    window.clear();

    shape.setFillColor({ 208, 247, 255, 255 });
    window.draw(shape);

    player1ScoreText.setPosition({ WINDOW_WIDTH / 4.2f, 200});
    window.draw(player1ScoreText);
    player2ScoreText.setPosition({ WINDOW_WIDTH / 4 * 2.5f , 200});
    window.draw(player2ScoreText);
    window.draw(bestScoreText);
    window.draw(playButton);
    window.draw(quitButton);
    window.draw(playText);
    window.draw(quitText);

    window.display();
}