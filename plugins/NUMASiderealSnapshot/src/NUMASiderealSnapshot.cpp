#include "NUMASiderealSnapshot.hpp"

#include <cmath>

#include <QJsonArray>
#include <QJsonValue>

NUMASiderealSnapshot::NUMASiderealSnapshot()
{
    setObjectName(QStringLiteral("NUMASiderealSnapshot"));
}

void NUMASiderealSnapshot::init()
{
}

void NUMASiderealSnapshot::draw(StelCore* core)
{
    Q_UNUSED(core)
}

double NUMASiderealSnapshot::getCallOrder(StelModuleActionName actionName) const
{
    Q_UNUSED(actionName)
    return 0.0;
}

QString NUMASiderealSnapshot::ayanamshaName(Ayanamsha ayanamsha)
{
    switch (ayanamsha)
    {
    case Ayanamsha::Lahiri:
        return QStringLiteral("Lahiri");
    case Ayanamsha::Raman:
    default:
        return QStringLiteral("Raman");
    }
}

double NUMASiderealSnapshot::normalizeDegrees(double degrees)
{
    double normalized = std::fmod(degrees, 360.0);
    if (normalized < 0.0)
        normalized += 360.0;
    return normalized;
}

double NUMASiderealSnapshot::siderealLongitude(double tropicalLongitudeDegrees,
                                               double ayanamshaOffsetDegrees)
{
    return normalizeDegrees(tropicalLongitudeDegrees - ayanamshaOffsetDegrees);
}

QJsonObject NUMASiderealSnapshot::toJson(const Snapshot& snapshot)
{
    QJsonObject root;
    root.insert(QStringLiteral("schema"), snapshot.schema);
    root.insert(QStringLiteral("capturedAtUtc"), snapshot.capturedAtUtc);

    QJsonObject config;
    config.insert(QStringLiteral("ayanamsha"),
                  ayanamshaName(snapshot.config.ayanamsha));
    config.insert(QStringLiteral("ayanamshaOffsetDegrees"),
                  snapshot.config.ayanamshaOffsetDegrees);
    config.insert(QStringLiteral("referenceFrame"),
                  snapshot.config.referenceFrame);
    root.insert(QStringLiteral("config"), config);

    QJsonArray placements;
    for (const Placement& placement : snapshot.placements)
    {
        QJsonObject item;
        item.insert(QStringLiteral("body"), placement.body);
        item.insert(QStringLiteral("tropicalLongitudeDegrees"),
                    normalizeDegrees(placement.tropicalLongitudeDegrees));
        item.insert(QStringLiteral("siderealLongitudeDegrees"),
                    siderealLongitude(placement.tropicalLongitudeDegrees,
                                      snapshot.config.ayanamshaOffsetDegrees));
        placements.append(item);
    }
    root.insert(QStringLiteral("placements"), placements);
    return root;
}

QByteArray NUMASiderealSnapshot::toJsonDocument(const Snapshot& snapshot)
{
    return QJsonDocument(toJson(snapshot)).toJson(QJsonDocument::Indented);
}

StelModule* NUMASiderealSnapshotStelPluginInterface::getStelModule() const
{
    return new NUMASiderealSnapshot();
}

StelPluginInfo NUMASiderealSnapshotStelPluginInterface::getPluginInfo() const
{
    StelPluginInfo info;
    info.id = QStringLiteral("NUMASiderealSnapshot");
    info.displayedName = QStringLiteral("NUMA Sidereal Snapshot");
    info.authors = QStringLiteral("NUMA / Antoine Bernard Maxwell");
    info.contact = QStringLiteral("https://github.com/ComuOn901/numa_stellarium");
    info.description = QStringLiteral(
        "Exports an explicit sidereal snapshot without changing Stellarium's ephemeris engine.");
    return info;
}
