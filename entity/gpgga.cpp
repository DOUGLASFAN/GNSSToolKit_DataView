#include "gpgga.h"
#include <QStringList>
#include <QDebug>

GPGGA::GPGGA(const QString &utcTime, const QString &latitude,
             const QString &latDirection, const QString &longitude,
             const QString &lonDirection, const QString &quality,
             const QString &numSatellites, const QString &hdop,
             const QString &altitude, const QString &altitudeUnits,
             const QString &geoidHeight, const QString &geoidHeightUnits,
             const QString &age, const QString &stationId) :
    utcTime(utcTime), latitude(latitude), latDirection(latDirection),
    longitude(longitude), lonDirection(lonDirection), quality(quality),
    numSatellites(numSatellites), hdop(hdop), altitude(altitude),
    altitudeUnits(altitudeUnits), geoidHeight(geoidHeight),
    geoidHeightUnits(geoidHeightUnits), age(age), stationId(stationId)
{
}

// Getter
QString GPGGA::getUtcTime() const { return utcTime; }
QString GPGGA::getLatitude() const { return latitude; }
QString GPGGA::getLatDirection() const { return latDirection; }
QString GPGGA::getLongitude() const { return longitude; }
QString GPGGA::getLonDirection() const { return lonDirection; }
QString GPGGA::getQuality() const { return quality; }
QString GPGGA::getNumSatellites() const { return numSatellites; }
QString GPGGA::getHdop() const { return hdop; }
QString GPGGA::getAltitude() const { return altitude; }
QString GPGGA::getAltitudeUnits() const { return altitudeUnits; }
QString GPGGA::getGeoidHeight() const { return geoidHeight; }
QString GPGGA::getGeoidHeightUnits() const { return geoidHeightUnits; }
QString GPGGA::getAge() const { return age; }
QString GPGGA::getStationId() const { return stationId; }

// Setter
void GPGGA::setUtcTime(const QString &value) { utcTime = value; }
void GPGGA::setLatitude(const QString &value) { latitude = value; }
void GPGGA::setLatDirection(const QString &value) { latDirection = value; }
void GPGGA::setLongitude(const QString &value) { longitude = value; }
void GPGGA::setLonDirection(const QString &value) { lonDirection = value; }
void GPGGA::setQuality(const QString &value) { quality = value; }
void GPGGA::setNumSatellites(const QString &value) { numSatellites = value; }
void GPGGA::setHdop(const QString &value) { hdop = value; }
void GPGGA::setAltitude(const QString &value) { altitude = value; }
void GPGGA::setAltitudeUnits(const QString &value) { altitudeUnits = value; }
void GPGGA::setGeoidHeight(const QString &value) { geoidHeight = value; }
void GPGGA::setGeoidHeightUnits(const QString &value) { geoidHeightUnits = value; }
void GPGGA::setAge(const QString &value) { age = value; }
void GPGGA::setStationId(const QString &value) { stationId = value; }

GPGGA GPGGA::fromString(const QString &nmeaString) {
    QStringList fields = nmeaString.split(',');

    if (fields.size() < 15 || fields[0] != "$GPGGA") {
        qDebug() << "Invalid GPGGA string:" << nmeaString;
        return GPGGA();
    }

    return GPGGA(
        fields[1], // UTC Time
        fields[2], // Latitude
        fields[3], // Latitude direction
        fields[4], // Longitude
        fields[5], // Longitude direction
        fields[6], // Quality indicator
        fields[7], // Number of satellites
        fields[8], // HDOP
        fields[9], // Altitude
        fields[10], // Altitude units
        fields[11], // Geoid height
        fields[12], // Geoid height units
        fields[13], // Age of differential GPS data
        fields[14].split('*')[0] // Station ID
    );
}
