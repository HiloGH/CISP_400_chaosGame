//PROJECT BY: Jason North and Kevin Chow

// Include important C++ libraries here
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <sstream>
#include <vector>
#include <random>

//Make the code easier to type with "using namespace"
using namespace sf;
using namespace std;

void printClick(Event e); // function I refactored from the given code that prints the coords of a mouseclick, if the event is a mouseclick -Jason

//random number prep -Jason
mt19937 rng(std::random_device{}());
uniform_int_distribution<int> dist(0, 2);


int main()
{
	// Create a video mode object
	VideoMode vm(1920, 1080);
	// Create and open a window for the game
	RenderWindow window(vm, "Chaos Game!!", Style::Default);
	
	vector<Vector2f> vertices;
	vector<Vector2f> points;

	//font setup -Jason
	Font font;
	if (!font.loadFromFile("fonts/ARIAL.TTF"))
	{
    	throw runtime_error("font didn't load :/");
	}
	
	Text prompt;
	prompt.setFont(font);
	prompt.setString("Click four points anywhere in this window. The first three will be the vertices of a triangle, and the fourth will begin the Chaos Game.");
	prompt.setCharacterSize(24);
	prompt.setFillColor(Color::White);	

	while (window.isOpen())	//running constantly; every frame.
	{
		/*
		****************************************
		Handle the players input
		****************************************
		*/
		Event event;
		while (window.pollEvent(event))
		{
		    if (event.type == Event::Closed)
		    {
					// Quit the game when the window is closed
					window.close();
		    }
		    if (event.type == sf::Event::MouseButtonPressed)
		    {
				if (event.mouseButton.button == sf::Mouse::Left)
				{
				    if(vertices.size() < 3)
				    {
						vertices.push_back(Vector2f(event.mouseButton.x, event.mouseButton.y));
						printClick(event);
			    	}
				    else if(points.size() == 0)
				    {
						///fourth click
						///push back to points vector
						points.push_back(Vector2f(event.mouseButton.x, event.mouseButton.y));
						printClick(event);
						cout << "^ fourth click!" << endl;
				    }
				}
		    }
		}
		if (Keyboard::isKeyPressed(Keyboard::Escape))
		{
			window.close();
		}
		/*
		****************************************
		Update
		****************************************
		*/
	
		if(points.size() > 0) ///generate more point(s)
		{
		    ///select random vertex
			int randVertex = dist(rng); //random number 0-2 -Jason
		    ///calculate midpoint between random vertex and the last point in the vector
			Vector2f midpoint(
				(points.back().x + vertices[randVertex].x) / 2,
				(points.back().y + vertices[randVertex].y) / 2
			);
		    ///push back the newly generated coord.
			points.push_back(midpoint);
		}
	
		/*
		****************************************
		Draw
		****************************************
		*/
		window.clear();
		window.draw(prompt);
		for(int i = 0; i < vertices.size(); i++)
		{
		    RectangleShape rect(Vector2f(10,10));
		    rect.setPosition(Vector2f(vertices[i].x, vertices[i].y));
		    rect.setFillColor(Color::Blue);
		    window.draw(rect);
		}
		///TODO:  Draw points

		for(int i = 0; i < points.size(); i++)
		{
		    RectangleShape rect(Vector2f(1,1));
		    rect.setPosition(Vector2f(points[i].x, points[i].y));
		    rect.setFillColor(Color::Red);
		    window.draw(rect);
		}

		window.display();
	}

	return 0;
}

void printClick(Event e) {
	cout << "the left button was pressed"  << std::endl;
	cout << "mouse x: " << e.mouseButton.x << std::endl;
	cout << "mouse y: " << e.mouseButton.y << std::endl;
}