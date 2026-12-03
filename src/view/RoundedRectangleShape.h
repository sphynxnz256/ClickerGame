#pragma once

//a rectangle with rounded corners, radius is clamped to half of the smaller side
class RoundedRectangleShape : public sf::Shape
{
private:
	sf::Vector2f m_size;
	float m_radius;
	std::size_t m_segments; //points per corner, minus one

	float getClampedRadius() const;

public:
	RoundedRectangleShape(sf::Vector2f size, float radius);

	std::size_t getPointCount() const override;
	sf::Vector2f getPoint(std::size_t index) const override;
};
