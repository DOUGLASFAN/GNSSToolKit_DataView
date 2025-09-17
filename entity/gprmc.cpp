#include "gprmc.h"
#include <QStringList>
#include <QDateTime>
#include <QDebug>

GPRMC::GPRMC(const QString &utcTime, const QString &status,
             const QString &latitude, const QString &latDirection,
             const QString &longitude, const QString &lonDirection,
             const QString &speed, const QString &course,
             const QString &date, const QString &magneticVariation,
             const QString &magVarDirection, const QString &mode) :
    utcTime(utcTime), status(status), latitude(latitude), latDirection(latDirection),
    longitude(longitude), lonDirection(lonDirection), speed(speed), course(course),
    date(date), magneticVariation(magneticVariation), magVarDirection(magVarDirection),
    mode(mode)
{
}

// Getter
QString GPRMC::getUtcTime() const { return utcTime; }
QString GPRMC::getStatus() const { return status; }
QString GPRMC::getLatitude() const { return latitude; }
QString GPRMC::getLatDirection() const { return latDirection; }
QString GPRMC::getLongitude() const { return longitude; }
QString GPRMC::getLonDirection() const { return lonDirection; }
QString GPRMC::getSpeed() const { return speed; }
QString GPRMC::getCourse() const { return course; }
QString GPRMC::getDate() const { return date; }
QString GPRMC::getMagneticVariation() const { return magneticVariation; }
QString GPRMC::getMagVarDirection() const { return magVarDirection; }
QString GPRMC::getMode() const { return mode; }

// Setter
void GPRMC::setUtcTime(const QString &value) { utcTime = value; }
void GPRMC::setStatus(const QString &value) { status = value; }
void GPRMC::setLatitude(const QString &value) { latitude = value; }
void GPRMC::setLatDirection(const QString &value) { latDirection = value; }
void GPRMC::setLongitude(const QString &value) { longitude = value; }
void GPRMC::setLonDirection(const QString &value) { lonDirection = value; }
void GPRMC::setSpeed(const QString &value) { speed = value; }
void GPRMC::setCourse(const QString &value) { course = value; }
void GPRMC::setDate(const QString &value) { date = value; }
void GPRMC::setMagneticVariation(const QString &value) { magneticVariation = value; }
void GPRMC::setMagVarDirection(const QString &value) { magVarDirection = value; }
void GPRMC::setMode(const QString &value) { mode = value; }

GPRMC GPRMC::fromString(const QString &nmeaString) {
    QStringList fields = nmeaString.split(',');

    if (fields.size() < 13 || fields[0] != "$GPRMC") {
        qDebug() << "Invalid GPRMC string:" << nmeaString;
        return GPRMC();
    }

    return GPRMC(
        fields[1], // UTC Time
        fields[2], // Status
        fields[3], // Latitude
        fields[4], // Latitude direction
        fields[5], // Longitude
        fields[6], // Longitude direction
        fields[7], // Speed over ground
        fields[8], // Course over ground
        fields[9], // Date
        fields.size() > 10 ? fields[10] : "", // Magnetic variation
        fields.size() > 11 ? fields[11] : "", // Magnetic variation direction
        fields.size() > 12 ? fields[12].split('*')[0] : "" // Mode
    );
}

QDateTime GPRMC::getDateTime() const {
    if (utcTime.length() >= 6 && date.length() == 6) {
        int hour = utcTime.mid(0, 2).toInt();
        int minute = utcTime.mid(2, 2).toInt();
        int second = utcTime.mid(4, 2).toInt();

        int day = date.mid(0, 2).toInt();
        int month = date.mid(2, 2).toInt();
        int year = 2000 + date.mid(4, 2).toInt();

        return QDateTime(QDate(year, month, day), QTime(hour, minute, second));
    }
    return QDateTime();
}
