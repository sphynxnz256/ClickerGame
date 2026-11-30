#include "stdafx.h"
#include "view/RoundedRectangleShape.h"

//constructors
RoundedRectangleShape::RoundedRectangleShape(sf::Vector2f size, float radius)
	: m_size(size), m_radius(radius), m_segments(8)
{
	update();
}

//private functions
float RoundedRectangleShape::getClampedRadius() const
{
	const float maxRadius = std::min(m_size.x, m_size.y) / 2.f;
	return std::clamp(m_radius, 0.f, maxRadius);
}

//sf::Shape overrides
std::size_t RoundedRectangleShape::getPointCount() const
{
	return 4 * (m_segments + 1);
}

sf::Vector2f RoundedRectangleShape::getPoint(std::size_t index) const
{
	const float radius = getClampedRadius();
	const std::size_t pointsPerCorner = m_segments + 1;
	const std::size_t corner = index / pointsPerCorner;
	const std::size_t step = index % pointsPerCorner;

	//corners go clockwise from the top right, each sweeps 90 degrees
	const float angle = sf::degrees(static_cast<float>(corner) * 90.f - 90.f
		+ 90.f * static_cast<float>(step) / static_cast<float>(m_segments)).asRadians();

	sf::Vector2f centre;
	switch (corner)
	{
	case 0:  centre = {m_size.x - radius, radius}; break;
	case 1:  centre = {m_size.x - radius, m_size.y - radius}; break;
	case 2:  centre = {radius, m_size.y - radius}; break;
	default: centre = {radius, radius}; break;
	}

	return {centre.x + radius * std::cos(angle), centre.y + radius * std::sin(angle)};
}
