#pragma once
#include "Event.h"

class EventContext;

// イベントまとまりクラス.
class EventHub
{
public:
	explicit EventHub() = default;
	~EventHub() = default;

	struct ControllerEvent
	{
		static Event OnGenerated;
		static Event OnDeleted;
		static Event OnUpdated;
		static Event OnDrawed;
		static Event OnStart;
		static Event OnFinish;
		static void dispatchGenerated(const EventContext& ctx);
		static void dispatchDeleted(const EventContext& ctx);
		static void dispatchUpdated(const EventContext& ctx);
		static void dispatchDrawed(const EventContext& ctx);
		static void dispatchStart(const EventContext& ctx);
		static void dispatchFinish(const EventContext& ctx);
	};

	struct AntEvent
	{
		static Event OnGenerated;
		static Event OnDeleted;
		static Event OnUpdated;
		static Event OnDrawed;
		static Event OnDeposit;
		static Event OnChooseNextNode;
		static Event OnCalculatePheromone;
		static void dispatchGenerated(const EventContext& ctx);
		static void dispatchDeleted(const EventContext& ctx);
		static void dispatchUpdated(const EventContext& ctx);
		static void dispatchDrawed(const EventContext& ctx);
		static void dispatchDeposit(const EventContext& ctx);
		static void dispatchChooseNextNode(const EventContext& ctx);
		static void dispatchCalculatePheromone(const EventContext& ctx);
	};

	struct ColonyEvent
	{
		static Event OnGenerated;
		static Event OnDeleted;
		static Event OnUpdated;
		static Event OnDrawed;
		static Event OnSpawnAnt;
		static void dispatchGenerated(const EventContext& ctx);
		static void dispatchDeleted(const EventContext& ctx);
		static void dispatchUpdated(const EventContext& ctx);
		static void dispatchDrawed(const EventContext& ctx);
		static void dispatchSpawnAnt(const EventContext& ctx);
	};

	struct NodeEvent
	{
		static Event OnGenerated;
		static Event OnDeleted;
		static Event OnUpdated;
		static Event OnDrawed;
		static void dispatchGenerated(const EventContext& ctx);
		static void dispatchDeleted(const EventContext& ctx);
		static void dispatchUpdated(const EventContext& ctx);
		static void dispatchDrawed(const EventContext& ctx);
	};

	struct PheromoneEvent
	{
		static Event OnGenerated;
		static Event OnDeleted;
		static Event OnUpdated;
		static Event OnDrawed;
		static Event OnEvaporation;
		static void dispatchGenerated(const EventContext& ctx);
		static void dispatchDeleted(const EventContext& ctx);
		static void dispatchUpdated(const EventContext& ctx);
		static void dispatchDrawed(const EventContext& ctx);
		static void dispatchEvaporation(const EventContext& ctx);
	};

	struct GraphEvent
	{
		static Event OnGenerated;
		static Event OnDeleted;
		static Event OnUpdated;
		static Event OnDrawed;
		static Event OnDecideNode;
		static Event OnDecideWeight;
		static Event OnCalculateHeuristic;
		static void dispatchGenerated(const EventContext& ctx);
		static void dispatchDeleted(const EventContext& ctx);
		static void dispatchUpdated(const EventContext& ctx);
		static void dispatchDrawed(const EventContext& ctx);
		static void dispatchDecideNode(const EventContext& ctx);
		static void dispatchDecideWeight(const EventContext& ctx);
		static void dispatchCalculateHeuristic(const EventContext& ctx);
	};

	struct StageEvent
	{
		static Event OnGenerated;
		static Event OnDeleted;
		static Event OnUpdated;
		static Event OnDrawed;
		static void dispatchGenerated(const EventContext& ctx);
		static void dispatchDeleted(const EventContext& ctx);
		static void dispatchUpdated(const EventContext& ctx);
		static void dispatchDrawed(const EventContext& ctx);
	};
};

