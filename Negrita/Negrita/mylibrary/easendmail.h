#ifndef EASENDMAIL_H
#define EASENDMAIL_H

#include "C:\Program Files (x86)\EASendMail\Include\tlh\EASendMailObj.tlh"
using namespace EASendMailObjLib;

#include "C:\Program Files (x86)\EASendMail\Include\tlh\msxml3.tlh"
using namespace MSXML2;

#include "iostream"
#include "list"

#include <QDebug>

#include "mylibrary/sistema.h"

const int ConnectNormal = 0;
const int ConnectSSLAuto = 1;
const int ConnectSTARTTLS = 2;
const int ConnectDirectSSL = 3;
const int ConnectTryTLS = 4;

const int AuthAuto = -1;
const int AuthLogin = 0;
const int AuthNtlm = 1;
const int AuthCramMd5 = 2;
const int AuthPlain = 3;
const int AuthMsn = 4;
const int AuthXoauth2 = 5;

class EASendMail
{
public:
    EASendMail();

    bool SendMailWithXOAUTH2(const char* lpszEmail, const char* lpszAccessToken);

    _bstr_t ParseParameter(const char* uri, const char* key);

    _bstr_t RequestAccessToken(const char* code, const char* redirectUri);

    bool DoOauthAndSendEmail();

public:
    void setRecipientName(std::string name) {
        this->recipientName = name;
    }
    void addRecipient(std::string recipient) {
        this->recipients.push_back(recipient);
    }
    void setSubject(std::string subject) {
        this->subject = subject;
    }
    void setBodyText(std::string bodyText) {
        this->bodyText = bodyText;
    }
    void addAttachment(std::string sPath) {
        this->attachments.push_back(sPath);
    }
    bool isEmailed() {
        return emailed;
    }
private:
    std::string recipientName;
    std::list<std::string> recipients;
    std::string subject;
    std::string bodyText;
    std::list<std::string> attachments;

    bool emailed;
};

#endif // EASENDMAIL_H
