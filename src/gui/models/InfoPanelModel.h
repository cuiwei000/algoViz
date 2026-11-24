#ifndef INFOPANELMODEL_H
#define INFOPANELMODEL_H

#include <QObject>
#include <QString>

class InfoPanelModel : public QObject {
    Q_OBJECT

public:
    static void Init(QObject* parent = nullptr);
    static InfoPanelModel* Get();

    Q_INVOKABLE void logInfo(const QString& message);
    Q_INVOKABLE void logMessage(const QString& message);
    Q_INVOKABLE void clearLog();

    ~InfoPanelModel() override;

signals:
    void messageLogged(const QString& message);
    void logClearRequested();

private:
    explicit InfoPanelModel(QObject* parent = nullptr);
    static InfoPanelModel* s_instance;
    Q_DISABLE_COPY_MOVE(InfoPanelModel)
};

#endif // INFOPANELMODEL_H
