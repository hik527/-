#include "../../stdafx.h"
#include "EventHub.h"

// ACO 全体のイベント.
Event EventHub::ControllerEvent::OnGenerated;
Event EventHub::ControllerEvent::OnDeleted;
Event EventHub::ControllerEvent::OnUpdated;
Event EventHub::ControllerEvent::OnDrawed;
Event EventHub::ControllerEvent::OnStart;
Event EventHub::ControllerEvent::OnFinish;
void EventHub::ControllerEvent::dispatchGenerated(const EventContext& ctx)
{
	OnGenerated.invoke(ctx);
}
void EventHub::ControllerEvent::dispatchDeleted(const EventContext& ctx)
{
	OnDeleted.invoke(ctx);
}
void EventHub::ControllerEvent::dispatchUpdated(const EventContext& ctx)
{
	OnUpdated.invoke(ctx);
}
void EventHub::ControllerEvent::dispatchDrawed(const EventContext& ctx)
{
	OnDrawed.invoke(ctx);
}
void EventHub::ControllerEvent::dispatchStart(const EventContext& ctx)
{
	OnStart.invoke(ctx);
}
void EventHub::ControllerEvent::dispatchFinish(const EventContext& ctx)
{
	OnFinish.invoke(ctx);
}



// アリのイベント.
Event EventHub::AntEvent::OnGenerated;
Event EventHub::AntEvent::OnDeleted;
Event EventHub::AntEvent::OnUpdated;
Event EventHub::AntEvent::OnDrawed;
Event EventHub::AntEvent::OnDeposit;
Event EventHub::AntEvent::OnChooseNextNode;
Event EventHub::AntEvent::OnCalculatePheromone;
void EventHub::AntEvent::dispatchGenerated(const EventContext& ctx)
{
	OnGenerated.invoke(ctx);
}
void EventHub::AntEvent::dispatchDeleted(const EventContext& ctx)
{
	OnDeleted.invoke(ctx);
}
void EventHub::AntEvent::dispatchUpdated(const EventContext& ctx)
{
	OnUpdated.invoke(ctx);
}
void EventHub::AntEvent::dispatchDrawed(const EventContext& ctx)
{
	OnDrawed.invoke(ctx);
}
void EventHub::AntEvent::dispatchDeposit(const EventContext& ctx)
{
	OnDeposit.invoke(ctx);
}
void EventHub::AntEvent::dispatchChooseNextNode(const EventContext& ctx)
{
	OnChooseNextNode.invoke(ctx);
}
void EventHub::AntEvent::dispatchCalculatePheromone(const EventContext& ctx)
{
	OnCalculatePheromone.invoke(ctx);
}



// アリの巣のイベント.
Event EventHub::ColonyEvent::OnGenerated;
Event EventHub::ColonyEvent::OnDeleted;
Event EventHub::ColonyEvent::OnUpdated;
Event EventHub::ColonyEvent::OnDrawed;
Event EventHub::ColonyEvent::OnSpawnAnt;
void EventHub::ColonyEvent::dispatchGenerated(const EventContext& ctx)
{
	OnGenerated.invoke(ctx);
}
void EventHub::ColonyEvent::dispatchDeleted(const EventContext& ctx)
{
	OnDeleted.invoke(ctx);
}
void EventHub::ColonyEvent::dispatchUpdated(const EventContext& ctx)
{
	OnUpdated.invoke(ctx);
}
void EventHub::ColonyEvent::dispatchDrawed(const EventContext& ctx)
{
	OnDrawed.invoke(ctx);
}
void EventHub::ColonyEvent::dispatchSpawnAnt(const EventContext& ctx)
{
	OnSpawnAnt.invoke(ctx);
}



// Node のイベント.
Event EventHub::NodeEvent::OnGenerated;
Event EventHub::NodeEvent::OnDeleted;
Event EventHub::NodeEvent::OnUpdated;
Event EventHub::NodeEvent::OnDrawed;
void EventHub::NodeEvent::dispatchGenerated(const EventContext& ctx)
{
	OnGenerated.invoke(ctx);
}
void EventHub::NodeEvent::dispatchDeleted(const EventContext& ctx)
{
	OnDeleted.invoke(ctx);
}
void EventHub::NodeEvent::dispatchUpdated(const EventContext& ctx)
{
	OnUpdated.invoke(ctx);
}
void EventHub::NodeEvent::dispatchDrawed(const EventContext& ctx)
{
	OnDrawed.invoke(ctx);
}



// フェロモンのイベント.
Event EventHub::PheromoneEvent::OnGenerated;
Event EventHub::PheromoneEvent::OnDeleted;
Event EventHub::PheromoneEvent::OnUpdated;
Event EventHub::PheromoneEvent::OnDrawed;
Event EventHub::PheromoneEvent::OnEvaporation;
void EventHub::PheromoneEvent::dispatchGenerated(const EventContext& ctx)
{
	OnGenerated.invoke(ctx);
}
void EventHub::PheromoneEvent::dispatchDeleted(const EventContext& ctx)
{
	OnDeleted.invoke(ctx);
}
void EventHub::PheromoneEvent::dispatchUpdated(const EventContext& ctx)
{
	OnUpdated.invoke(ctx);
}
void EventHub::PheromoneEvent::dispatchDrawed(const EventContext& ctx)
{
	OnDrawed.invoke(ctx);
}
void EventHub::PheromoneEvent::dispatchEvaporation(const EventContext& ctx)
{
	OnEvaporation.invoke(ctx);
}



// グラフのイベント.
Event EventHub::GraphEvent::OnGenerated;
Event EventHub::GraphEvent::OnDeleted;
Event EventHub::GraphEvent::OnUpdated;
Event EventHub::GraphEvent::OnDrawed;
Event EventHub::GraphEvent::OnDecideNode;
Event EventHub::GraphEvent::OnDecideWeight;
Event EventHub::GraphEvent::OnCalculateHeuristic;
void EventHub::GraphEvent::dispatchGenerated(const EventContext& ctx)
{
	OnGenerated.invoke(ctx);
}
void EventHub::GraphEvent::dispatchDeleted(const EventContext& ctx)
{
	OnDeleted.invoke(ctx);
}
void EventHub::GraphEvent::dispatchUpdated(const EventContext& ctx)
{
	OnUpdated.invoke(ctx);
}
void EventHub::GraphEvent::dispatchDrawed(const EventContext& ctx)
{
	OnDrawed.invoke(ctx);
}
void EventHub::GraphEvent::dispatchDecideNode(const EventContext& ctx)
{
	OnDecideNode.invoke(ctx);
}
void EventHub::GraphEvent::dispatchDecideWeight(const EventContext& ctx)
{
	OnDecideWeight.invoke(ctx);
}
void EventHub::GraphEvent::dispatchCalculateHeuristic(const EventContext& ctx)
{
	OnCalculateHeuristic.invoke(ctx);
}



// ステージのイベント.
Event EventHub::StageEvent::OnGenerated;
Event EventHub::StageEvent::OnDeleted;
Event EventHub::StageEvent::OnUpdated;
Event EventHub::StageEvent::OnDrawed;
void EventHub::StageEvent::dispatchGenerated(const EventContext& ctx)
{
	OnGenerated.invoke(ctx);
}
void EventHub::StageEvent::dispatchDeleted(const EventContext& ctx)
{
	OnDeleted.invoke(ctx);
}
void EventHub::StageEvent::dispatchUpdated(const EventContext& ctx)
{
	OnUpdated.invoke(ctx);
}
void EventHub::StageEvent::dispatchDrawed(const EventContext& ctx)
{
	OnDrawed.invoke(ctx);
}
