#ifndef NUMASIDEREALSNAPSHOT_HPP
#define NUMASIDEREALSNAPSHOT_HPP

#include "StelModule.hpp"
#include "StelPluginInterface.hpp"

#include <QJsonObject>
#include <QJsonDocument>
#include <QString>
#include <QVector>

class NUMASiderealSnapshot final : public StelModule
{
public:
    enum class Ayanamsha { Raman, Lahiri };

    struct Config
    {
        Ayanamsha ayanamsha = Ayanamsha::Raman;
        double ayanamshaOffsetDegrees = 0.0;
        QString referenceFrame = QStringLiteral("sidereal-ecliptic-of-date");
    };

    struct Placement
    {
        QString body;
        double tropicalLongitudeDegrees = 0.0;
    };

    struct Snapshot
    {
        QString schema = QStringLiteral("numa.sidereal-snapshot/v1");
        QString capturedAtUtc;
        Config config;
        QVector<Placement> placements;
    };

    NUMASiderealSnapshot();
    ~NUMASiderealSnapshot() override = default;

    void init() override;
    void draw(StelCore* core) override;
    double getCallOrder(StelModuleActionName actionName) const override;

    static QString ayanamshaName(Ayanamsha ayanamsha);
    static double normalizeDegrees(double degrees);
    static double siderealLongitude(double tropicalLongitudeDegrees,
                                    double ayanamshaOffsetDegrees);
    static QJsonObject toJson(const Snapshot& snapshot);
    static QByteArray toJsonDocument(const Snapshot& snapshot);

private:
    Q_DISABLE_COPY(NUMASiderealSnapshot)
};

class NUMASiderealSnapshotStelPluginInterface final
    : public QObject, public StelPluginInterface
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID StelPluginInterface_iid)
    Q_INTERFACES(StelPluginInterface)

public:
    StelModule* getStelModule() const override;
    StelPluginInfo getPluginInfo() const override;
    QObjectList getExtensionList() const override { return {}; }
};

#endif
