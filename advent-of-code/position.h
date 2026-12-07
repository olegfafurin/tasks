#pragma once
#include <memory>
#include <string>
#include <utility>
#include <unordered_map>


class Position;

class PositionRepository {
	std::unordered_map<std::string, std::unique_ptr<Position>> data;
	std::unordered_map<std::string, std::pair<int, int>> cache;
public:
	explicit PositionRepository(std::unordered_map<std::string, std::unique_ptr<Position>> positions);
	std::pair<int, int> get(const std::string& key);

	PositionRepository(const PositionRepository&) = delete;
    PositionRepository& operator=(const PositionRepository&) = delete;

    PositionRepository(PositionRepository&&) = default;
    PositionRepository& operator=(PositionRepository&&) = default;
};


class Position {
public:
	virtual ~Position() = default;

	virtual std::pair<int, int> get(PositionRepository& positionRepository) = 0;
};


class AbsolutePosition: public Position {
	int x, y;
public:
	AbsolutePosition(int x, int y);

	std::pair<int, int> get(PositionRepository& positionRepository) override;
};

class RelativePosition: public Position {
	std::string origin;
	std::pair<int, int> displacement;
public:
	RelativePosition(std::string origin, int x, int y);

	std::pair<int, int> get(PositionRepository& positionRepository) override;
};

class MiddlePosition: public Position {
	std::string p1, p2;
public:
	MiddlePosition(std::string p1, std::string p2);

	std::pair<int, int> get(PositionRepository& positionRepository) override;
};