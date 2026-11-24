#include "InfoPanelModel.h"

InfoPanelModel* InfoPanelModel::s_instance = nullptr;

void InfoPanelModel::Init(QObject* parent) {
    if (!s_instance) {
        s_instance = new InfoPanelModel(parent);
    }
}

InfoPanelModel* InfoPanelModel::Get() {
    if (!s_instance) Init(nullptr);
    return s_instance;
}

InfoPanelModel::InfoPanelModel(QObject* parent) : QObject(parent) {
}

InfoPanelModel::~InfoPanelModel() = default;

void InfoPanelModel::logInfo(const QString& message) {
    emit messageLogged(message);
}

void InfoPanelModel::logMessage(const QString& message) {
    logInfo(message);
}

void InfoPanelModel::clearLog() {
    emit logClearRequested();
}
