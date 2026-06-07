#pragma once
class EventContext
{
public:
	explicit EventContext() = default;
	~EventContext() = default;
	String message;
	double timestamp;
};

