#ifndef GPGGA_H
#define GPGGA_H

#include <QString>

class GPGGA
{
public:
    GPGGA(const QString &utcTime = "", const QString &latitude = "",
          const QString &latDirection = "", const QString &longitude = "",
          const QString &lonDirection = "", const QString &quality = "",
          const QString &numSatellites = "", const QString &hdop = "",
          const QString &altitude = "", const QString &altitudeUnits = "",
          const QString &geoidHeight = "", const QString &geoidHeightUnits = "",
          const QString &age = "", const QString &stationId = "");

    // Getter
    QString getUtcTime() const;
    QString getLatitude() const;
    QString getLatDirection() const;
    QString getLongitude() const;
    QString getLonDirection() const;
    QString getQuality() const;
    QString getNumSatellites() const;
    QString getHdop() const;
    QString getAltitude() const;
    QString getAltitudeUnits() const;
    QString getGeoidHeight() const;
    QString getGeoidHeightUnits() const;
    QString getAge() const;
    QString getStationId() const;

    // Setter
    void setUtcTime(const QString &value);
    void setLatitude(const QString &value);
    void setLatDirection(const QString &value);
    void setLongitude(const QString &value);
    void setLonDirection(const QString &value);
    void setQuality(const QString &value);
    void setNumSatellites(const QString &value);
    void setHdop(const QString &value);
    void setAltitude(const QString &value);
    void setAltitudeUnits(const QString &value);
    void setGeoidHeight(const QString &value);
    void setGeoidHeightUnits(const QString &value);
    void setAge(const QString &value);
    void setStationId(const QString &value);

    static GPGGA fromString(const QString &nmeaString);

private:
    QString utcTime;
    QString latitude;
    QString latDirection;
    QString longitude;
    QString lonDirection;
    QString quality;
    QString numSatellites;
    QString hdop;
    QString altitude;
    QString altitudeUnits;
    QString geoidHeight;
    QString geoidHeightUnits;
    QString age;
    QString stationId;
};

#endif // GPGGA_H
