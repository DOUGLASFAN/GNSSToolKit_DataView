#include "gpgsa.h"
#include <QStringList>
#include <QDebug>

GPGSA::GPGSA(const QString &mode, const QString &fixType,
             const QVector<QString> &satellitePrns,
             const QString &pdop, const QString &hdop, const QString &vdop) :
    mode(mode), fixType(fixType), satellitePrns(satellitePrns),
    pdop(pdop), hdop(hdop), vdop(vdop)
{
}

// Getter
QString GPGSA::getMode() const { return mode; }
QString GPGSA::getFixType() const { return fixType; }
QVector<QString> GPGSA::getSatellitePrns() const { return satellitePrns; }
QString GPGSA::getPdop() const { return pdop; }
QString GPGSA::getHdop() const { return hdop; }
QString GPGSA::getVdop() const { return vdop; }

// Setter
void GPGSA::setMode(const QString &value) { mode = value; }
void GPGSA::setFixType(const QString &value) { fixType = value; }
void GPGSA::setSatellitePrns(const QVector<QString> &value) { satellitePrns = value; }
void GPGSA::setPdop(const QString &value) { pdop = value; }
void GPGSA::setHdop(const QString &value) { hdop = value; }
void GPGSA::setVdop(const QString &value) { vdop = value; }

GPGSA GPGSA::fromString(const QString &nmeaString) {
    QStringList fields = nmeaString.split(',');

    if (fields.size() < 18 || fields[0] != "$GPGSA") {
        qDebug() << "Invalid GPGSA string:" << nmeaString;
        return GPGSA();
    }

    QVector<QString> satellitePrns;
    for (int i = 2; i <= 13; i++) {
        if (i < fields.size() && !fields[i].isEmpty()) {
            satellitePrns.append(fields[i]);
        }
    }

    return GPGSA(
        fields[1], // Mode
        fields[2], // Fix type
        satellitePrns, // Satellite PRNs
        fields.size() > 14 ? fields[14] : "", // PDOP
        fields.size() > 15 ? fields[15] : "", // HDOP
        fields.size() > 16 ? fields[16].split('*')[0] : "" // VDOP
    );
}
