#include "VisualizationModel.h"
#include "../algorithms/classicSearch/UninformedSearch.h"
#include "../algorithms/classicSearch/InformedSearch.h"
#include "../algorithms/advancedplanning/LocalSearch.h"
#include "../problems/RomaniaProblem.h"
#include "../problems/NQueensProblem.h"
#include <QDebug>
#include <QThread>

using namespace searching;

VisualizationModel::VisualizationModel(QObject* parent)
    : QObject(parent),
      myIsRunning(false),
      mySpeed(5),
      myCurrentAlgorithm("Select Algorithm"),
      myAlgorithmCategory("classicSearch"),
      myProblemType("Romania"),
      myCurrentStepIndex(0),
      myLastAlgorithmName(""),
    myTimer(nullptr),
    myInfoPanelModel(InfoPanelModel::Get()) {
    myClassicAlgorithms.clear();
    myClassicAlgorithms.append("Select Algorithm");
    myClassicAlgorithms.append("BFS");
    myClassicAlgorithms.append("DFS");
    myClassicAlgorithms.append("Uniform Cost");
    myClassicAlgorithms.append("Greedy Best First");
    myClassicAlgorithms.append("A*");
    myClassicAlgorithms.append("Depth Limited");
    myClassicAlgorithms.append("Iterative Deepening DFS");
    myClassicAlgorithms.append("Iterative Deepening A*");
    myClassicAlgorithms.append("Weighted A*");
    myAdvancedAlgorithms.clear();
    myAdvancedAlgorithms.append("Select Algorithm");
    myAdvancedAlgorithms.append("Hill Climbing");
    myAdvancedAlgorithms.append("Simulated Annealing");
    myAdvancedAlgorithms.append("Local Beam");
    myAdvancedAlgorithms.append("Genetic Algorithm");
    myAlgorithms = myClassicAlgorithms;
    myBoardSize = 8;
    myProblem = std::make_unique<RomaniaProblem>();
    loadProblemData();
    
    myTimer = new QTimer(this);
    connect(myTimer, &QTimer::timeout, this, &VisualizationModel::onTimerTimeout);

    
}

VisualizationModel::~VisualizationModel() = default;

void VisualizationModel::loadProblemData() {
    myCities.clear();
    myRoads.clear();
    myQueens.clear();

    if (myProblemType == "Romania") {
        auto* romania = dynamic_cast<RomaniaProblem*>(myProblem.get());
        if (romania) {
            auto coords = romania->getAllCoordinates();
            for (const auto& city : coords) {
                QVariantMap map;
                map["name"] = QString::fromStdString(city.name);
                map["x"] = city.x;
                map["y"] = city.y;
                myCities.append(map);
            }
            auto roads = romania->getAllRoads();
            for (const auto& road : roads) {
                QVariantMap map;
                map["from"] = QString::fromStdString(road.from);
                map["to"] = QString::fromStdString(road.to);
                map["distance"] = road.distance;
                myRoads.append(map);
            }
        }
    } else if (myProblemType == "NQueens") {
        auto initial = myProblem->getInitialState();
        auto queensState = std::dynamic_pointer_cast<NQueensState>(initial);
        if (queensState) {
            myBoardSize = queensState->n;
            for (int col = 0; col < queensState->n; ++col) {
                QVariantMap map;
                map["col"] = col;
                map["row"] = queensState->queens[col];
                myQueens.append(map);
            }
        }
    }

    emit citiesChanged();
    emit roadsChanged();
    emit queensChanged();
    emit boardSizeChanged();
}

InfoPanelModel* VisualizationModel::infoPanelModel() const {
    return myInfoPanelModel;
}

bool VisualizationModel::isRunning() const {
    return myIsRunning;
}

int VisualizationModel::speed() const {
    return mySpeed;
}

void VisualizationModel::setSpeed(int speed) {
    if (mySpeed == speed)
        return;

    mySpeed = speed;
    emit speedChanged();
    
    if (myIsRunning) {
        int interval = 1000 - (mySpeed - 1) * 100;
        if (interval < 50) interval = 50;
        myTimer->setInterval(interval);
    }
}

QVariantList VisualizationModel::cities() const { return myCities; }
QVariantList VisualizationModel::roads() const { return myRoads; }
QVariantList VisualizationModel::visitedNodes() const { return myVisitedNodes; }
QVariantList VisualizationModel::pathNodes() const { return myPathNodes; }
QString VisualizationModel::currentNode() const { return myCurrentNode; }

QString VisualizationModel::startNode() const {
    auto* romania = dynamic_cast<RomaniaProblem*>(myProblem.get());
    if (romania) return QString::fromStdString(romania->getStartCity());
    return "Arad";
}

void VisualizationModel::setStartNode(const QString& node) {
    if (startNode() == node) 
        return;
    auto* romania = dynamic_cast<RomaniaProblem*>(myProblem.get());
    if (!romania) 
        return;
    romania->setStartCity(node.toStdString());
    emit startNodeChanged();
    reset();
}

QString VisualizationModel::goalNode() const {
    auto* romania = dynamic_cast<RomaniaProblem*>(myProblem.get());
    if (romania) 
        return QString::fromStdString(romania->getGoalCity());
    return "Bucharest";
}

void VisualizationModel::setGoalNode(const QString& node) {
    if (goalNode() == node) 
        return;
    auto* romania = dynamic_cast<RomaniaProblem*>(myProblem.get());
    if (!romania) 
        return;
    romania->setGoalCity(node.toStdString());
    emit goalNodeChanged();
    reset();
}

QString VisualizationModel::currentAlgorithm() const {
    return myCurrentAlgorithm;
}

void VisualizationModel::setCurrentAlgorithm(const QString& name) {
    if (myCurrentAlgorithm == name) 
        return;
    myCurrentAlgorithm = name;
    emit currentAlgorithmChanged();
}

QString VisualizationModel::algorithmCategory() const {
    return myAlgorithmCategory;
}

void VisualizationModel::setAlgorithmCategory(const QString& category) {
    if (myAlgorithmCategory == category) 
        return;
    myAlgorithmCategory = category;
    emit algorithmCategoryChanged();

    if (myAlgorithmCategory == "advancedplanning") {
        myProblemType = "NQueens";
        myProblem = std::make_unique<NQueensProblem>(myBoardSize);
        myAlgorithms = myAdvancedAlgorithms;
    } else {
        myProblemType = "Romania";
        myProblem = std::make_unique<RomaniaProblem>();
        myAlgorithms = myClassicAlgorithms;
    }
    myCurrentAlgorithm = "Select Algorithm";
    emit currentAlgorithmChanged();
    emit algorithmsChanged();
    emit problemTypeChanged();
    loadProblemData();
    reset();
}

QString VisualizationModel::problemType() const {
    return myProblemType;
}

QVariantList VisualizationModel::algorithms() const {
    return myAlgorithms;
}

QVariantList VisualizationModel::classicAlgorithms() const {
    return myClassicAlgorithms;
}

QVariantList VisualizationModel::advancedAlgorithms() const {
    return myAdvancedAlgorithms;
}

QVariantList VisualizationModel::queens() const {
    return myQueens;
}

int VisualizationModel::boardSize() const {
    return myBoardSize;
}

void VisualizationModel::startAlgorithm(const QString& algorithmName) {
    if (myIsRunning) 
        return;

    if (myAllVisitedStates.empty() || algorithmName != myLastAlgorithmName) {
        reset();
        executeAlgorithm(algorithmName);
    }
    
    if (myAllVisitedStates.empty()) {
        myInfoPanelModel->logInfo("No algorithm executed or empty result.");
        return;
    }

    myIsRunning = true;
    emit isRunningChanged();
    
    int interval = 1000 - (mySpeed - 1) * 100;
    if (interval < 50) interval = 50;
    myTimer->start(interval);
    myInfoPanelModel->logInfo("Algorithm started: " + algorithmName);
    myInfoPanelModel->logInfo(QString("Algorithm calculated. Steps: %1, Cost: %2").arg(myAllVisitedStates.size()).arg(myResult.totalCost));
}

void VisualizationModel::resume() {
    if (myIsRunning) 
        return;
    if (myAllVisitedStates.empty()) 
        return;

    myIsRunning = true;
    emit isRunningChanged();
    myTimer->start(); 
    myInfoPanelModel->logInfo("Algorithm resumed");
}

void VisualizationModel::pause() {
    if (!myIsRunning) 
        return;

    myIsRunning = false;
    emit isRunningChanged();
    myTimer->stop();
    
    myInfoPanelModel->logInfo("Algorithm paused");
}

void VisualizationModel::reset() {
    pause();
    
    myVisitedNodes.clear();
    myPathNodes.clear();
    myAllVisitedStates.clear();
    myCurrentStepIndex = 0;
    myCurrentNode = "";
    myQueens.clear();
    
    myResult = SearchResult(); // Reset result
    
    emit visitedNodesChanged();
    emit pathNodesChanged();
    emit currentNodeChanged();
    emit queensChanged();
    
    
    myInfoPanelModel->logInfo("Visualization reset");
}

void VisualizationModel::executeAlgorithm(const QString& algorithmName) {
    if (algorithmName == "Select Algorithm") 
        return;
    
    myLastAlgorithmName = algorithmName;
    
    if (myAlgorithmCategory == "classicSearch") {
        if (algorithmName == "BFS") {
            myAlgorithm = std::make_unique<BreadthFirstSearch>();
        } else if (algorithmName == "DFS") {
            myAlgorithm = std::make_unique<DepthFirstSearch>();
        } else if (algorithmName == "Uniform Cost") {
            myAlgorithm = std::make_unique<UniformCostSearch>();
        } else if (algorithmName == "Greedy Best First") {
            myAlgorithm = std::make_unique<GreedyBestFirstSearch>();
        } else if (algorithmName == "A*") {
            myAlgorithm = std::make_unique<AStarSearch>();
        } else if (algorithmName == "Depth Limited") {
            myAlgorithm = std::make_unique<DepthLimitedSearch>(5); 
        } else if (algorithmName == "Iterative Deepening DFS") {
            myAlgorithm = std::make_unique<IterativeDeepeningDFS>();
        } else if (algorithmName == "Iterative Deepening A*") {
            myAlgorithm = std::make_unique<IterativeDeepeningAStar>();
        } else if (algorithmName == "Weighted A*") {
            myAlgorithm = std::make_unique<WeightedAStarSearch>(1.5);
        } else {
            myInfoPanelModel->logInfo("Unknown algorithm: " + algorithmName);
            return;
        }
    } else {
        if (algorithmName == "Hill Climbing") {
            myAlgorithm = std::make_unique<HillClimbingSearch>();
        } else if (algorithmName == "Simulated Annealing") {
            myAlgorithm = std::make_unique<SimulatedAnnealingSearch>();
        } else if (algorithmName == "Local Beam") {
            myAlgorithm = std::make_unique<LocalBeamSearch>(5);
        } else if (algorithmName == "Genetic Algorithm") {
            myAlgorithm = std::make_unique<GeneticAlgorithm>();
        } else {
            myInfoPanelModel->logInfo("Unknown algorithm: " + algorithmName);
            return;
        }
    }
    
    myInfoPanelModel->logInfo("Running algorithm..." + algorithmName);
    myResult = myAlgorithm->search(*myProblem);
    
    myAllVisitedStates = myResult.visitedStates;   
    if (myAllVisitedStates.empty()) {
        auto initial = myProblem->getInitialState();
        if (initial) myAllVisitedStates.push_back(initial);
    }
    
    myCurrentStepIndex = 0;
}

void VisualizationModel::stepForward() {
    if (myAllVisitedStates.empty()) 
        return;
    
    if (myCurrentStepIndex < myAllVisitedStates.size()) {
        auto state = myAllVisitedStates[myCurrentStepIndex];
        if (myProblemType == "Romania") {
            auto cityState = std::dynamic_pointer_cast<RomaniaCityState>(state);
            if (cityState) {
                QString cityName = QString::fromStdString(cityState->city);
                myCurrentNode = cityName;
                emit currentNodeChanged();
                
                bool alreadyVisited = false;
                for (const auto& v : myVisitedNodes) {
                    if(v.toString() == cityName) {
                        alreadyVisited = true;
                        break;
                    }
                }
                if (!alreadyVisited) {
                    myVisitedNodes.append(cityName);
                    emit visitedNodesChanged();
                }
            }
        } else if (myProblemType == "NQueens") {
            auto queensState = std::dynamic_pointer_cast<NQueensState>(state);
            if (queensState) {
                myQueens.clear();
                myBoardSize = queensState->n;
                for (int col = 0; col < queensState->n; ++col) {
                    QVariantMap map;
                    map["col"] = col;
                    map["row"] = queensState->queens[col];
                    myQueens.append(map);
                }
                emit queensChanged();
                emit boardSizeChanged();
            }
        }
        
        myCurrentStepIndex++;
    } else {
        if (myProblemType == "Romania") {
            if (myPathNodes.isEmpty() && !myResult.solution.empty()) {
                auto currentState = myProblem->getInitialState();
                auto cityState = std::dynamic_pointer_cast<RomaniaCityState>(currentState);
                if (cityState) myPathNodes.append(QString::fromStdString(cityState->city));
                
                for (const auto& action : myResult.solution) {
                    currentState = myProblem->getResult(*currentState, action);
                    cityState = std::dynamic_pointer_cast<RomaniaCityState>(currentState);
                    if (cityState) myPathNodes.append(QString::fromStdString(cityState->city));
                }
                emit pathNodesChanged();
                const QString statusText = myResult.success ? "Success" : "Failed";
                myInfoPanelModel->logInfo(QString("Algorithm finished. Status: %1, Nodes Expanded: %2, Total Cost: %3")
                    .arg(statusText)
                    .arg(myResult.nodesExpanded)
                    .arg(myResult.totalCost, 0, 'f', 2));
                
                pause();
            }
        } else {
            const QString statusText = myResult.success ? "Success" : "Failed";
            myInfoPanelModel->logInfo(QString("Algorithm finished. Status: %1, Nodes Expanded: %2, Total Cost: %3")
                .arg(statusText)
                .arg(myResult.nodesExpanded)
                .arg(myResult.totalCost, 0, 'f', 2));
            pause();
        }
    }
}

void VisualizationModel::onTimerTimeout() {
    stepForward();
    
    if (myCurrentStepIndex >= myAllVisitedStates.size() && (myProblemType != "Romania" || !myPathNodes.isEmpty())) {
        pause();
    }
}
