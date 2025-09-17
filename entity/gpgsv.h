#ifndef GPGSV_H
#define GPGSV_H

#include <QString>
#include <QVector>

struct SatelliteInfo {
    QString prn;
    QString elevation;
    QString azimuth;
    QString snr;
};

class GPGSV
{
public:
    GPGSV(const QString &totalMessages = "", const QString &messageNumber = "",
          const QString &totalSatellites = "",
          const QVector<SatelliteInfo> &satellites = QVector<SatelliteInfo>());

    // Getter
    QString getTotalMessages() const;
    QString getMessageNumber() const;
    QString getTotalSatellites() const;
    QVector<SatelliteInfo> getSatellites() const;

    // Setter
    void setTotalMessages(const QString &value);
    void setMessageNumber(const QString &value);
    void setTotalSatellites(const QString &value);
    void setSatellites(const QVector<SatelliteInfo> &value);

    static GPGSV fromString(const QString &nmeaString);

private:
    QString totalMessages;
    QString messageNumber;
    QString totalSatellites;
    QVector<SatelliteInfo> satellites;
};

#endif // GPGSV_H
