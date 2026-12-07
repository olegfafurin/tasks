#include <string>
#include <utility>
#include <unordered_map>
#include <iostream>
#include "position.h"


PositionRepository::PositionRepository(std::unordered_map<std::string, std::unique_ptr<Position>> positions)
    : data(std::move(positions)) {}

std::pair<int, int> PositionRepository::get(const std::string& key) {
	std::cout << "Lookup for " << key  << ": ";
	if (!cache.contains(key)) {
		std::cout << "eval:\n";
		cache[key] = data[key]->get(*this);
	} 
	std::cout << key << " is found: (" << cache[key].first << ',' << cache[key].second << ")\n";
	return cache[key];
}

AbsolutePosition::AbsolutePosition(int x, int y): x(x), y(y) {
}

std::pair<int, int> AbsolutePosition::get(PositionRepository& positionRepository) {
	std::cout << "absolute: (" << x << ',' << y << ")\n";
	return {x, y};
}

RelativePosition::RelativePosition(std::string origin, int x, int y): origin(origin), displacement(x, y) {
}

std::pair<int, int> RelativePosition::get(PositionRepository& positionRepository) {
	auto originPos = positionRepository.get(origin);
	std::cout << "relative: (" << originPos.first + displacement.first << ',' << originPos.second + displacement.second << ")\n";
	return {originPos.first + displacement.first, originPos.second + displacement.second};
}

MiddlePosition::MiddlePosition(std::string p1, std::string p2): p1(p1), p2(p2) {

}

std::pair<int, int> MiddlePosition::get(PositionRepository& positionRepository) {
	auto pos1 = positionRepository.get(p1);
	auto pos2 = positionRepository.get(p2);
	if ((pos1.first - pos2.first) % 2 != 0 || (pos1.second - pos2.second) % 2 != 0) {
		std::cout << "Error: coordinates are not integer for the middle of " << p1 << "(" << pos1.first << ',' << pos1.second << ") and " << p2 << "(" << pos2.first << ',' << pos2.second << ")\n";
	}
	int x = (pos1.first + pos2.first) / 2;
	int y = (pos1.second + pos2.second) / 2;
	std::cout << "middle: (" << x << ',' << y << ")\n";
	return {x, y};
}