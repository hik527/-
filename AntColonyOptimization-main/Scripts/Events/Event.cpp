#include "../../stdafx.h"
#include "Event.h"
#include "EventContext.h"

Event& Event::operator+=(const Handler& h)
{
	m_handlers.push_back(h);
	return *this;
}

void Event::invoke(const EventContext& ctx)
{
	for (auto& it : m_handlers) it(ctx);
}
