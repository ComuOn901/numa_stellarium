#include <QtTest>

#include "../NUMASiderealSnapshot.hpp"

class TestNUMASiderealSnapshot : public QObject
{
    Q_OBJECT

private slots:
    void normalizesAngles()
    {
        QCOMPARE(NUMASiderealSnapshot::normalizeDegrees(-10.0), 350.0);
        QCOMPARE(NUMASiderealSnapshot::normalizeDegrees(370.0), 10.0);
    }

    void appliesAyanamshaOffset()
    {
        QCOMPARE(NUMASiderealSnapshot::siderealLongitude(10.0, 24.0), 346.0);
        QCOMPARE(NUMASiderealSnapshot::siderealLongitude(350.0, 24.0), 326.0);
    }

    void exportsVersionedSnapshot()
    {
        NUMASiderealSnapshot::Snapshot snapshot;
        snapshot.capturedAtUtc = QStringLiteral("2027-01-01T00:00:00Z");
        snapshot.config.ayanamsha =
            NUMASiderealSnapshot::Ayanamsha::Lahiri;
        snapshot.config.ayanamshaOffsetDegrees = 24.0;
        snapshot.placements.append(
            {QStringLiteral("Sun"), 10.0});

        const QJsonObject json = NUMASiderealSnapshot::toJson(snapshot);
        QCOMPARE(json.value(QStringLiteral("schema")).toString(),
                 QStringLiteral("numa.sidereal-snapshot/v1"));
        QCOMPARE(json.value(QStringLiteral("config"))
                     .toObject()
                     .value(QStringLiteral("ayanamsha"))
                     .toString(),
                 QStringLiteral("Lahiri"));
        QCOMPARE(json.value(QStringLiteral("placements"))
                     .toArray()
                     .first()
                     .toObject()
                     .value(QStringLiteral("siderealLongitudeDegrees"))
                     .toDouble(),
                 346.0);
    }
};

QTEST_GUILESS_MAIN(TestNUMASiderealSnapshot)
#include "testNUMASiderealSnapshot.moc"
