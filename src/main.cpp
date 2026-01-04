#include <glad/glad.h>
#include <SFML/Window.hpp>
#include <SFML/OpenGL.hpp>
#include <iostream>

#include "Camera.hpp"
#include "Input.hpp"

class Application {
public:
    void run() {
        createWindow();
        initGL();
        loop();
    }

private:
    sf::Window window;
    Camera camera;
    Input input;

    sf::Clock clock;

    void createWindow() {
        sf::ContextSettings settings;
        settings.depthBits = 24;
        settings.majorVersion = 3;
        settings.minorVersion = 3;

        window.create(
            sf::VideoMode(800, 600),
            "Camera + Input Test",
            sf::Style::Default,
            settings
        );

        window.setVerticalSyncEnabled(true);
        window.setMouseCursorGrabbed(true);
        window.setMouseCursorVisible(false);
    }

    void initGL() {
        if (!gladLoadGL()) {
            std::cerr << "Failed to init GLAD\n";
            std::exit(-1);
        }

        glEnable(GL_DEPTH_TEST);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    }

    void loop() {
        while (window.isOpen()) {
            handleEvents();

            float dt = clock.restart().asSeconds();

            input.update(window, camera, dt);

            render();
        }
    }

    void handleEvents() {
        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (auto* resize = event->getIf<sf::Event::Resized>())
                glViewport(0, 0, resize->size.x, resize->size.y);
        }
    }

    void render() {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

       
        window.display();
    }
};

int main() {
    Application app;
    app.run();
    return 0;
}