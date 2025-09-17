#include "nmea.h"
#include <QDebug>

NMEA::NMEA() {}

GPRMC NMEA::getRMC() const {
    return _rmc;
}

GPGGA NMEA::getGGA() const {
    return _gga;
}

QVector<GPGSA> NMEA::getGSAList() const {
    return _gsaList;
}

QVector<GPGSV> NMEA::getGSVList() const {
    return _gsvList;
}

void NMEA::setRMC(const GPRMC &rmc) {
    this->_rmc = rmc;
}

void NMEA::setGGA(const GPGGA &gga) {
    this->_gga = gga;
}

void NMEA::setGSAList(const QVector<GPGSA> &gsaList) {
    this->_gsaList = gsaList;
}

void NMEA::setGSVList(const QVector<GPGSV> &gsvList) {
    this->_gsvList = gsvList;
}

void NMEA::addGSA(const GPGSA &gsa) {
    _gsaList.append(gsa);
}

void NMEA::addGSV(const GPGSV &gsv) {
    _gsvList.append(gsv);
}

void NMEA::clearGSAList() {
    _gsaList.clear();
}

void NMEA::clearGSVList() {
    _gsvList.clear();
}

NMEA NMEA::fromNMEAStrings(const QVector<QString> &nmeaStrings) {
    NMEA nmea;

    for (const QString &nmeaString : nmeaStrings) {
        if (nmeaString.startsWith("$GPRMC")) {
            nmea.setRMC(GPRMC::fromString(nmeaString));
        } else if (nmeaString.startsWith("$GPGGA")) {
            nmea.setGGA(GPGGA::fromString(nmeaString));
        } else if (nmeaString.startsWith("$GPGSA")) {
            nmea.addGSA(GPGSA::fromString(nmeaString));
        } else if (nmeaString.startsWith("$GPGSV")) {
            nmea.addGSV(GPGSV::fromString(nmeaString));
        }
    }

    return nmea;
}
