// PROJECT BY: Jason North and Kevin Chow
// Include important C++ libraries here
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <sstream>
#include <vector>
#include <random>

// Make the code easier to type with "using namespace"
using namespace sf;
using namespace std;

void printClick(Event e);

// function with switch to return ratio from number of vertices - Kevin
float getRatio(size_t n) 
{
    switch (n)
    {
    case 3:  return 0.5f;
    case 4:  return 0.5f; 
    case 5:  return 0.618f;
    case 6:  return 0.667f; 
    case 7:  return 0.692f;
    case 8:  return 0.707f;
    case 9:  return 0.742f; 
    case 10: return 0.764f;
    default: return 0.5f;
    }
}

// function to generate point depending on number of vertices - Kevin
void generateNextPoint(const vector<Vector2f>& vertices, vector<Vector2f>& points, mt19937& rng, int& lastVertex)
{
    if (vertices.size() < 3 || points.empty())
{
        return;
    }
    int n = vertices.size();
    float r = getRatio(n);
    uniform_int_distribution<int> dist(0, n - 1);
    int randVertex = dist(rng);
    // after 4 vertices, avoid picking the same vertex twice in a row
    if (n >= 4)
    {
        while (randVertex == lastVertex)
        {
            randVertex = dist(rng);
        }
    }
    lastVertex = randVertex;
    // calculate next point using the ratio distance based on number of vertices - Jason
    Vector2f point(
        points.back().x + r * (vertices[randVertex].x - points.back().x),
        points.back().y + r * (vertices[randVertex].y - points.back().y)
    );
    points.push_back(point);
}


// function to reset vertices and fractal - Kevin
void resetChaosGame(vector<Vector2f>& vertices, vector<Vector2f>& points, bool& started, int& lastVertex, Text& prompt)
{
    vertices.clear();
    points.clear();
    started = false;
    lastVertex = -1;
    prompt.setString(
        "Left-click 3 to 10 vertices. Press E to start, Space for instant fractal, R to reset."
    );
    cout << "game reset!\n" << endl;
}

// function to output coordinates of left click - Jason
void printClick(Event e)
{
    cout << "the left button was pressed" << std::endl;
    cout << "mouse x: " << e.mouseButton.x << std::endl;
    cout << "mouse y: " << e.mouseButton.y << std::endl;
}

// random number prep - Jason
mt19937 rng(std::random_device{}());

int main()
{
    VideoMode vm(1920, 1080);
    RenderWindow window(vm, "Chaos Game!!", Style::Default);

    vector<Vector2f> vertices;
    vector<Vector2f> points;

    bool started = false;
    int lastVertex = -1;
    const int numInstantPoints = 25000;

    // font setup - Jason
    Font font;
    if (!font.loadFromFile("fonts/ARIAL.TTF"))
    {
        throw runtime_error("font didn't load :/");
    }

    // prompt setup - Jason
    Text prompt;
    prompt.setFont(font);
    prompt.setString("Left-click 3 to 10 vertices. Press E to start, Space for instant fractal, R to reset.");
    prompt.setCharacterSize(24);
    prompt.setFillColor(Color::White);

    while (window.isOpen())
    {
        /* ****************************************
           Handle the players input
        **************************************** */
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
            }

            if (event.type == sf::Event::MouseButtonPressed)
            {
                // left-click up to 10 vertices before starting - Kevin
                if (event.mouseButton.button == sf::Mouse::Left && !started && vertices.size() < 10)
                {
                    vertices.push_back(Vector2f(event.mouseButton.x, event.mouseButton.y));
                    printClick(event);
                    if (vertices.size() >= 0)
                    {
                        prompt.setString(
                            "Vertices: " + to_string(vertices.size()) +
                            "/10 (Minimum 3). Press E to start, Space for instant fractal, R to reset."
                        );
                    }
                }
            }

            if (event.type == sf::Event::KeyPressed)
            {
                // press E once >=3 vertices to start forming fractal - Kevin
                if (event.key.code == sf::Keyboard::E && !started && vertices.size() >= 3)
                {
                    // push back last vertice to points vector, as if the fourth click - Jason
                    points.push_back(vertices.back());
                    started = true;
                    lastVertex = -1;
                    prompt.setString("Running... Press Space for instant fractal or R to reset.");
                    cout << "fractal started forming..." << endl;
                }

                // press space once >= 3 vertices to quickly generate multiple points - Kevin
                if (event.key.code == sf::Keyboard::Space && vertices.size() >= 3)
                {
                    if (points.empty())
                    {
                        points.push_back(vertices.back());
                        lastVertex = -1;
                    }
                    started = true;
                    for (int i = 0; i < numInstantPoints; i++)
                    {
                        generateNextPoint(vertices, points, rng, lastVertex);
                    }
                    prompt.setString(
                        "Generated " + to_string(points.size()) + " points! Press Space for more or R to reset."
                    );
                    cout << "instant fractal formed!" << endl;
                }

                // press R to reset chaos game - Kevin
                if (event.key.code == sf::Keyboard::R)
                {
                    resetChaosGame(vertices, points, started, lastVertex, prompt);
                }
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::Escape))
        {
            window.close();
        }

        /* ****************************************
           Update
        **************************************** */
        if (started && !points.empty() && vertices.size() >= 3)
        {
            generateNextPoint(vertices, points, rng, lastVertex);
        }

        /* ****************************************
           Draw
        **************************************** */
        window.clear();
        window.draw(prompt);

        for (size_t i = 0; i < vertices.size(); i++)
        {
            RectangleShape rect(Vector2f(10, 10));
            rect.setPosition(Vector2f(vertices[i].x, vertices[i].y));
            rect.setFillColor(Color::Blue);
            window.draw(rect);
        }

        // draw points using rectangles - Jason
        for (size_t i = 0; i < points.size(); i++)
        {
            RectangleShape rect(Vector2f(1, 1));
            rect.setPosition(Vector2f(points[i].x, points[i].y));
            rect.setFillColor(Color::Red);
            window.draw(rect);
        }

        window.display();
    }

    return 0;
}