#include "nmea.h"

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

void NMEA::addGsa(const GPGSA &gsa) {
    _gsaList.append(gsa);
}

void NMEA::addGsv(const GPGSV &gsv) {
    _gsvList.append(gsv);
}

void NMEA::clearGsaList() {
    _gsaList.clear();
}

void NMEA::clearGsvList() {
    _gsvList.clear();
}

NMEA NMEA::fromNmeaStrings(const QVector<QString> &nmeaStrings) {
    NMEA nmea;
    GPRMC rmc;
    GPGGA gga;
    QVector<GPGSA> gsaList;
    QVector<GPGSV> gsvList;

    // 解析NMEA字符串并填充相应的数据结构
    foreach (const QString &str, nmeaStrings) {
        if (str.startsWith("$GPRMC")) {
            // 假设存在GPRMC的解析函数
            rmc = GPRMC::fromString(str);
            nmea.setRMC(rmc);
        } else if (str.startsWith("$GPGGA")) {
            // 假设存在GPGGA的解析函数
            gga = GPGGA::fromString(str);
            nmea.setGGA(gga);
        } else if (str.startsWith("$GPGSA")) {
            // 假设存在GPGSA的解析函数
            GPGSA gsa = GPGSA::fromString(str);
            nmea.addGsa(gsa);
        } else if (str.startsWith("$GPGSV")) {
            // 假设存在GPGSV的解析函数
            GPGSV gsv = GPGSV::fromString(str);
            nmea.addGsv(gsv);
        }
    }

    return nmea;
}
