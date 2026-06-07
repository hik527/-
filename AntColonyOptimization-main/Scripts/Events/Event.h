#pragma once

class EventContext;

// C# の event 型を再現.
class Event
{
public:
	using Handler = std::function<void(const EventContext&)>;
	Event& operator+=(const Handler& h);	// イベントの登録.
	explicit Event() = default;
	~Event() = default;

private:
	friend class EventHub;
	std::vector<Handler> m_handlers;
	void invoke(const EventContext& ctx);	// イベントの発火.
};

