#include <SFML/Graphics.hpp>
#include <cmath>

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Raycasting");
    window.setFramerateLimit(60);
    int map[10][10] = {
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
    };
    sf::Clock clock;
    float playerX = 1.5f, playerY = 1.5f;
    float dirX = 1.0f, dirY = 0.0f;
    float planeX = 0.0f, planeY = 0.66f;
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }
        float deltaTime = clock.restart().asSeconds();
        float moveSpeed = deltaTime * 3.0f;
        float rotSpeed = deltaTime * 2.0f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
            if (map[int(playerX + dirX * moveSpeed)][int(playerY)] == 0) playerX += dirX * moveSpeed;
            if (map[int(playerX)][int(playerY + dirY * moveSpeed)] == 0) playerY += dirY * moveSpeed;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
            if (map[int(playerX - dirX * moveSpeed)][int(playerY)] == 0) playerX -= dirX * moveSpeed;
            if (map[int(playerX)][int(playerY - dirY * moveSpeed)] == 0) playerY -= dirY * moveSpeed;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
            float oldDirX = dirX;
            dirX = dirX * cos(rotSpeed) - dirY * sin(rotSpeed);
            dirY = oldDirX * sin(rotSpeed) + dirY * cos(rotSpeed);
            float oldPlaneX = planeX;
            planeX = planeX * cos(rotSpeed) - planeY * sin(rotSpeed);
            planeY = oldPlaneX * sin(rotSpeed) + planeY * cos(rotSpeed);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
            float oldDirX = dirX;
            dirX = dirX * cos(-rotSpeed) - dirY * sin(-rotSpeed);
            dirY = oldDirX * sin(-rotSpeed) + dirY * cos(-rotSpeed);
            float oldPlaneX = planeX;
            planeX = planeX * cos(-rotSpeed) - planeY * sin(-rotSpeed);
            planeY = oldPlaneX * sin(-rotSpeed) + planeY * cos(-rotSpeed);
        }
        window.clear();
        for (int x = 0; x < 800; x++) {
            float cameraX = 2.0f * x / 800 - 1;
            float rayDirX = dirX + planeX * cameraX;
            float rayDirY = dirY + planeY * cameraX;
            int mapX = int(playerX);
            int mapY = int(playerY);
            float delDistX = std::abs(1 / rayDirX);
            float delDistY = std::abs(1 / rayDirY);
            float sideDistX, sideDistY;
            sideDistX = (rayDirX < 0) ? (playerX - mapX) * delDistX : (mapX + 1.0f - playerX) * delDistX;
            sideDistY = (rayDirY < 0) ? (playerY - mapY) * delDistY : (mapY + 1.0f - playerY) * delDistY;
            int stepX = (rayDirX < 0) ? -1 : 1;
            int stepY = (rayDirY < 0) ? -1 : 1;
            bool hit = false;
            int side;
            while (!hit) {
                if (sideDistX < sideDistY) {
                    sideDistX += delDistX;
                    mapX += stepX;
                    side = 0;
                } else {
                    sideDistY += delDistY;
                    mapY += stepY;
                    side = 1;
                }
                if (map[mapX][mapY] == 1) {
                    hit = true;
                }
            }
            float perpWallDist;
            if (side == 0) {
                perpWallDist = sideDistX - delDistX;
            } else {
                perpWallDist = sideDistY - delDistY;
            }
            int lineHeight = (int)(600 / perpWallDist);
            int drawStart = -lineHeight / 2 + 300;
            if (drawStart < 0) drawStart = 0;
            int drawEnd = lineHeight / 2 + 300;
            if (drawEnd >= 600) drawEnd = 599;
            sf::Color color = (side == 1) ? sf::Color(0, 200, 0) : sf::Color(0, 100, 0);
            sf::Vertex line[] = {
                sf::Vertex(sf::Vector2f(x, drawStart), color),
                sf::Vertex(sf::Vector2f(x, drawEnd), color)
            };
            window.draw(line, 2, sf::Lines);
        }
        window.display(); 
    }
    return 0;
}