#include <SFML/Graphics.hpp>

// Gravity source class
class GravitySource {
	sf::Vector2f pos;
	float strength;
	sf::CircleShape s;


public:
	GravitySource(float posX, float posY, float strength) {
		pos.x = posX;
		pos.y = posY;
		this->strength = strength;

		s.setPosition(pos);
		s.setFillColor(sf::Color::White);
		s.setRadius(10.f);
	}

	// Draw the source
	void render(sf::RenderWindow& win) {
		win.draw(s);
	}

	// Getters
	sf::Vector2f getPos() const { return pos; }
	float getStrength() const { return strength; }
};

// Particle class
class Particle {
	sf::Vector2f pos;
	sf::Vector2f vel;
	float strength;
	sf::CircleShape s;

public:
	Particle(float posX, float posY, float velX, float velY, sf::Color color) {
		pos.x = posX;
		pos.y = posY;

		vel.x = velX;
		vel.y = velY;

		s.setRadius(8.f);
		s.setOrigin({ s.getRadius(), s.getRadius() });
		s.setPosition(pos);
		s.setFillColor(color);
	}

	// Draw particle
	void render(sf::RenderWindow& win) {
		s.setPosition(pos);
		win.draw(s);
	}

	// Apply gravity physics from source
	void updatePhysics(const GravitySource& s) {
		// Vector from particle to source
		float distanceX = s.getPos().x - pos.x;
		float distanceY = s.getPos().y - pos.y;

		// Distance from particle to source 
		float distance = sqrt(distanceX * distanceX + distanceY * distanceY);
		if (distance < 1.f) return;

		// Normalize direction
		float inverseDistance = 1.f / distance;
		float normalizedX = inverseDistance * distanceX;
		float normalizedY = inverseDistance * distanceY;

		// Follow inverse square law
		float inverseSquareDropoff = inverseDistance * inverseDistance;

		// Acceleration toward the source
		float accelerationX = normalizedX * s.getStrength() * inverseSquareDropoff;
		float accelerationY = normalizedY * s.getStrength() * inverseSquareDropoff;

		// Update velocity and positon
		vel.x += accelerationX;
		vel.y += accelerationY;
		pos.x += vel.x;
		pos.y += vel.y;
	}
};

int main() {
	// Define default window
	const int w = 1600;
	const int h = 900;
	sf::RenderWindow window(sf::VideoMode({ w, h }), "GravitySim");

	// Set framerate limit
	window.setFramerateLimit(60);

	// One gravity source at the center
	GravitySource source(w / 2, h / 2, 8000);

	// Three particles with different positions, velocities, and colors
	Particle particle1(600, 700, 4, 0, sf::Color::Red);
	Particle particle2(300, 400, 3, 2, sf::Color::Green);
	Particle particle3(1000, 600, -5, 1, sf::Color::Cyan);
	Particle particle4(500, 300, -4, 1, sf::Color::Magenta);

	// While window is open
	while (window.isOpen()) {
		while (std::optional event = window.pollEvent()) {
			// Handle events
			if (event->is<sf::Event::Closed>()) window.close();
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Escape)) window.close();
		}

		// Clear window
		window.clear(sf::Color(14, 16, 18));

		// Update simulation
		particle1.updatePhysics(source);
		particle2.updatePhysics(source);
		particle3.updatePhysics(source);
		particle4.updatePhysics(source);

		// Draw everything
		source.render(window);
		particle1.render(window);
		particle2.render(window);
		particle3.render(window);
		particle4.render(window);

		// Display
		window.display();
	}

	return 0;
}