#include "gpgsv.h"
#include <QStringList>
#include <QDebug>

GPGSV::GPGSV(const QString &totalMessages, const QString &messageNumber,
             const QString &totalSatellites,
             const QVector<SatelliteInfo> &satellites) :
    totalMessages(totalMessages), messageNumber(messageNumber),
    totalSatellites(totalSatellites), satellites(satellites)
{
}

// Getter
QString GPGSV::getTotalMessages() const { return totalMessages; }
QString GPGSV::getMessageNumber() const { return messageNumber; }
QString GPGSV::getTotalSatellites() const { return totalSatellites; }
QVector<SatelliteInfo> GPGSV::getSatellites() const { return satellites; }

// Setter
void GPGSV::setTotalMessages(const QString &value) { totalMessages = value; }
void GPGSV::setMessageNumber(const QString &value) { messageNumber = value; }
void GPGSV::setTotalSatellites(const QString &value) { totalSatellites = value; }
void GPGSV::setSatellites(const QVector<SatelliteInfo> &value) { satellites = value; }

GPGSV GPGSV::fromString(const QString &nmeaString) {
    QStringList fields = nmeaString.split(',');

    if (fields.size() < 4 || fields[0] != "$GPGSV") {
        qDebug() << "Invalid GPGSV string:" << nmeaString;
        return GPGSV();
    }

    QVector<SatelliteInfo> satelliteList;

    for (int i = 3; i + 3 < fields.size(); i += 4) {
        if (i + 3 >= fields.size()) break;

        SatelliteInfo info;
        info.prn = fields[i];
        info.elevation = fields[i + 1];
        info.azimuth = fields[i + 2];

        QString snrField = fields[i + 3];
        if (snrField.contains('*')) {
            info.snr = snrField.split('*')[0];
        } else {
            info.snr = snrField;
        }

        satelliteList.append(info);
    }

    return GPGSV(
        fields[1], // Total number of messages
        fields[2], // Message number
        fields[3], // Total number of satellites in view
        satelliteList // Satellite information
    );
}
