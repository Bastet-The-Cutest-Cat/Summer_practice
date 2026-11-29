#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

struct CircleObject {
    float x, y;
    float vx, vy;
    float radius;
    sf::Color color;
};

float getDistance(CircleObject a, CircleObject b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

void resolveCollision(CircleObject& a, CircleObject& b, float bounce) {
    float dist = getDistance(a, b);
    float minDist = a.radius + b.radius;

    if (dist < minDist && dist > 0.0f) {
        // Единичный вектор направления от центра одного кружка к другому
        float nx = (b.x - a.x) / dist;
        float ny = (b.y - a.y) / dist;

        // Раздвигаем кружки на половину глубины пересечения, чтобы они не слипались
        float overlap = (minDist - dist) / 2.0f;
        a.x -= nx * overlap;
        a.y -= ny * overlap;
        b.x += nx * overlap;
        b.y += ny * overlap;

        b.vx += nx * bounce;
        b.vy += ny * bounce;
    }
}

int main() {
    int mode = 1;
    int teamSize = 3;

    cout << "Top-Down Football\n";
    cout << "1 - Player vs Computer\n";
    cout << "2 - Player vs Player\n";
    cout << "Select mode: ";
    cin >> mode;

    cout << "Players per team (1-5): ";
    cin >> teamSize;
    if (teamSize < 1) teamSize = 1;
    if (teamSize > 5) teamSize = 5;

    const unsigned int WIDTH = 1000;
    const unsigned int HEIGHT = 600;
    const float GOAL_TOP = 200.0f;
    const float GOAL_BOTTOM = 400.0f;

    sf::RenderWindow window(sf::VideoMode({WIDTH, HEIGHT}), "Football");
    window.setFramerateLimit(60);

    CircleObject ball = { WIDTH / 2.0f, HEIGHT / 2.0f, 0, 0, 15.0f, sf::Color::White };

    vector<CircleObject> team1;
    vector<CircleObject> team2;

    for (int i = 0; i < teamSize; i++) {
        // Равномерно распределяем игроков по высоте поля
        float startY = (static_cast<float>(HEIGHT) / (teamSize + 1)) * (i + 1);
        team1.push_back({ 250.0f, startY, 0, 0, 22.0f, sf::Color::Blue });
        team2.push_back({ 750.0f, startY, 0, 0, 22.0f, sf::Color::Red });
    }

    int active1 = 0;
    int active2 = 0;
    int score1 = 0;
    int score2 = 0;

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                // Переключение по кругу с помощью остатка от деления
                if (keyPressed->code == sf::Keyboard::Key::Space) {
                    active1 = (active1 + 1) % teamSize;
                }
                if (mode == 2 && keyPressed->code == sf::Keyboard::Key::Enter) {
                    active2 = (active2 + 1) % teamSize;
                }
            }
        }

        float playerSpeed = 4.0f;

        for (int i = 0; i < teamSize; i++) {
            team1[i].vx = 0;
            team1[i].vy = 0;

            if (i == active1) {
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) team1[i].vy = -playerSpeed;
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) team1[i].vy = playerSpeed;
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) team1[i].vx = -playerSpeed;
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) team1[i].vx = playerSpeed;
            } else {
                // Неактивные напарники просто подстраиваются под высоту мяча
                if (team1[i].y < ball.y - 10) team1[i].vy = playerSpeed * 0.4f;
                if (team1[i].y > ball.y + 10) team1[i].vy = -playerSpeed * 0.4f;
            }
        }

        if (mode == 1) {
            // ИИ находит ближайшего к мячу бота, чтобы бежать за мячом только одним игроком
            float minDist = 99999.0f;
            for (int i = 0; i < teamSize; i++) {
                float d = getDistance(team2[i], ball);
                if (d < minDist) {
                    minDist = d;
                    active2 = i;
                }
            }
        }

        for (int i = 0; i < teamSize; i++) {
            team2[i].vx = 0;
            team2[i].vy = 0;

            if (i == active2 && mode == 2) {
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))    team2[i].vy = -playerSpeed;
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))  team2[i].vy = playerSpeed;
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))  team2[i].vx = -playerSpeed;
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) team2[i].vx = playerSpeed;
            } else if (i == active2 && mode == 1) {
                // Делим разницу координат на расстояние, чтобы получить направление к мячу с одинаковой скоростью по диагонали и по прямой
                float dist = getDistance(team2[i], ball);
                if (dist > 0) {
                    team2[i].vx = ((ball.x - team2[i].x) / dist) * (playerSpeed * 0.85f);
                    team2[i].vy = ((ball.y - team2[i].y) / dist) * (playerSpeed * 0.85f);
                }
            } else {
                if (team2[i].y < ball.y - 10) team2[i].vy = playerSpeed * 0.4f;
                if (team2[i].y > ball.y + 10) team2[i].vy = -playerSpeed * 0.4f;
            }
        }

        for (int i = 0; i < teamSize; i++) {
            team1[i].x += team1[i].vx;
            team1[i].y += team1[i].vy;
            team2[i].x += team2[i].vx;
            team2[i].y += team2[i].vy;

            resolveCollision(team1[i], ball, 6.0f);
            resolveCollision(team2[i], ball, 6.0f);
        }

        for (int i = 0; i < teamSize; i++) {
            // Начинаем с i + 1, чтобы не проверять одну и ту же пару игроков дважды
            for (int j = i + 1; j < teamSize; j++) {
                resolveCollision(team1[i], team1[j], 1.0f);
                resolveCollision(team2[i], team2[j], 1.0f);
            }
            for (int j = 0; j < teamSize; j++) {
                resolveCollision(team1[i], team2[j], 1.0f);
            }
        }

        ball.x += ball.vx;
        ball.y += ball.vy;
        // Имитация трения о газон, чтобы мяч постепенно останавливался
        ball.vx *= 0.98f;
        ball.vy *= 0.98f;

        if (ball.y - ball.radius < 0) { ball.y = ball.radius; ball.vy = -ball.vy; }
        if (ball.y + ball.radius > HEIGHT) { ball.y = HEIGHT - ball.radius; ball.vy = -ball.vy; }

        bool goalScored = false;
        if (ball.x - ball.radius < 0) {
            if (ball.y > GOAL_TOP && ball.y < GOAL_BOTTOM) {
                score2++;
                goalScored = true;
            } else {
                ball.x = ball.radius;
                ball.vx = -ball.vx;
            }
        }
        if (ball.x + ball.radius > WIDTH) {
            if (ball.y > GOAL_TOP && ball.y < GOAL_BOTTOM) {
                score1++;
                goalScored = true;
            } else {
                ball.x = WIDTH - ball.radius;
                ball.vx = -ball.vx;
            }
        }

        if (goalScored) {
            cout << "GOAL! Blue " << score1 << " : " << score2 << " Red\n";
            ball.x = WIDTH / 2.0f;
            ball.y = HEIGHT / 2.0f;
            ball.vx = 0;
            ball.vy = 0;
            for (int i = 0; i < teamSize; i++) {
                float startY = (static_cast<float>(HEIGHT) / (teamSize + 1)) * (i + 1);
                team1[i].x = 250.0f; team1[i].y = startY;
                team2[i].x = 750.0f; team2[i].y = startY;
            }
        }

        window.clear(sf::Color(34, 139, 34));

        sf::RectangleShape centerLine({4.0f, static_cast<float>(HEIGHT)});
        centerLine.setPosition({WIDTH / 2.0f - 2.0f, 0.0f});
        window.draw(centerLine);

        sf::CircleShape centerCircle(70.0f);
        // Смещаем точку привязки из верхнего левого угла в центр фигуры
        centerCircle.setOrigin({70.0f, 70.0f});
        centerCircle.setPosition({WIDTH / 2.0f, HEIGHT / 2.0f});
        centerCircle.setFillColor(sf::Color::Transparent);
        centerCircle.setOutlineThickness(4.0f);
        window.draw(centerCircle);

        sf::RectangleShape leftGoal({15.0f, GOAL_BOTTOM - GOAL_TOP});
        leftGoal.setPosition({0.0f, GOAL_TOP});
        window.draw(leftGoal);

        sf::RectangleShape rightGoal({15.0f, GOAL_BOTTOM - GOAL_TOP});
        rightGoal.setPosition({WIDTH - 15.0f, GOAL_TOP});
        window.draw(rightGoal);

        for (int i = 0; i < teamSize; i++) {
            sf::CircleShape shape(team1[i].radius);
            shape.setOrigin({team1[i].radius, team1[i].radius});
            shape.setPosition({team1[i].x, team1[i].y});
            shape.setFillColor(team1[i].color);
            if (i == active1) {
                shape.setOutlineThickness(4.0f);
                shape.setOutlineColor(sf::Color::Yellow);
            }
            window.draw(shape);
        }

        for (int i = 0; i < teamSize; i++) {
            sf::CircleShape shape(team2[i].radius);
            shape.setOrigin({team2[i].radius, team2[i].radius});
            shape.setPosition({team2[i].x, team2[i].y});
            shape.setFillColor(team2[i].color);
            if (i == active2 && mode == 2) {
                shape.setOutlineThickness(4.0f);
                shape.setOutlineColor(sf::Color::Yellow);
            }
            window.draw(shape);
        }

        sf::CircleShape ballShape(ball.radius);
        ballShape.setOrigin({ball.radius, ball.radius});
        ballShape.setPosition({ball.x, ball.y});
        ballShape.setFillColor(ball.color);
        window.draw(ballShape);

        window.display();
    }

    return 0;
}
