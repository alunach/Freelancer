#include "easendmail.h"

EASendMail::EASendMail()
{
    emailed = false;
}

bool EASendMail::SendMailWithXOAUTH2(const char* lpszEmail, const char* lpszAccessToken)
{
    IMailPtr oSmtp = NULL;
    oSmtp.CreateInstance(__uuidof(EASendMailObjLib::Mail));
    oSmtp->LicenseCode = _bstr_t("TryIt");

    // Gmail SMTP server address
    oSmtp->ServerAddr = _bstr_t("smtp.gmail.com");
    // Using 587 port, you can also use 465 or 25 port
    oSmtp->ServerPort = 587;

    // Enable SSL/TLS connection
    oSmtp->ConnectType = ConnectSSLAuto;

    //  XOAUTH 2.0 authentication
    oSmtp->AuthType = AuthXoauth2;
    // set user authentication
    oSmtp->UserName = lpszEmail;
    // use access token as password
    oSmtp->Password = lpszAccessToken;

    // Your email address
    oSmtp->FromAddr = lpszEmail;    
    std::list<std::string>::iterator it;
    qDebug()<<"recipients";
    for (it = recipients.begin(); it != recipients.end(); ++it){
        qDebug() << it->c_str();
        oSmtp->AddRecipient(_bstr_t(recipientName.c_str()),
            _bstr_t(it->c_str()), 0);
    }

    oSmtp->Subject = _bstr_t(subject.c_str());
    oSmtp->BodyText = _bstr_t(bodyText.c_str());

    qDebug()<<"attachments";
    for (it = attachments.begin(); it != attachments.end(); ++it){
        qDebug() << it->c_str();
        oSmtp->AddAttachment(_bstr_t(it->c_str()));
    }

    qDebug()<<"start to send email using OAUTH 2.0 ...\n";

    if (oSmtp->SendMail() == 0) {
        qDebug()<<"The email has been submitted to server successfully!\n";
        return true;
    } else {
        qDebug()<<"%s\n"<<(const char*)oSmtp->GetLastErrDescription();
        return false;
    }
}


// client configuration
// You should create your client id and client secret,
// do not use the following client id in production environment, it is used for test purpose only.
//731216145963-qlal5v679g9cmjphhj398ac30rnut7pt.apps.googleusercontent.com
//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
const char* clientID = "435167641462-h8p8d7otth3los7r758s7kckhhm0300a.apps.googleusercontent.com";
const char* clientSecret = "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";
const char* scope = "openid%20profile%20email%20https://mail.google.com";
const char* authUri = "https://accounts.google.com/o/oauth2/auth";
const char* tokenUri = "https://oauth2.googleapis.com/token";
const char* projectId = "oauth-service-353823";
const char* auth_provider_x509_cert_url = "https://www.googleapis.com/oauth2/v1/certs";
const char* redirect_uris = "http://localhost";

// path?parameter1=value1&parameter2=value2#anchor;
_bstr_t EASendMail::ParseParameter(const char* uri, const char* key)
{
    _bstr_t value = "";
    if (uri == NULL || key == NULL)
        return value;

    const char* p = strchr(uri, '?');
    p = (p != NULL) ? p + 1 : uri;

    do
    {
        if (_strnicmp(p, key, strlen(key)) == 0)
        {
            p += strlen(key);
            const char* pend = strpbrk(p, "&#");
            if (pend != NULL)
            {
                char* buf = new char[pend - p + 1];
                memcpy(buf, p, pend - p);
                buf[pend - p] = '\0';
                value = buf;

                delete[] buf;
            }
            else
            {
                value = p;
            }

            return value;
        }

        p = strchr(p, '&');
        if (p) p++;

    } while (p);

    return value;
}

_bstr_t EASendMail::RequestAccessToken(const char* code, const char* redirectUri)
{
    printf("Exchanging code for tokens...\n");

    _bstr_t responseText = "";
    try
    {
        IServerXMLHTTPRequestPtr httpRequest = NULL;
        httpRequest.CreateInstance(__uuidof(MSXML2::ServerXMLHTTP));
        if (httpRequest == NULL)
        {
            printf("Failed to create XML HTTP Object, please make sure you install MSXML 3.0 on your machine.\n");
            return responseText;
        }

        _bstr_t tokenRequestBody = "code=";
        tokenRequestBody += code;
        tokenRequestBody += "&redirect_uri=";
        tokenRequestBody += redirectUri;
        tokenRequestBody += "&client_id=";
        tokenRequestBody += clientID;
        tokenRequestBody += "&client_secret=";
        tokenRequestBody += clientSecret;
        tokenRequestBody += "&project_id=";
        tokenRequestBody += projectId;
        tokenRequestBody += "&auth_provider_x509_cert_url=";
        tokenRequestBody += auth_provider_x509_cert_url;
        tokenRequestBody += "&grant_type=authorization_code";

        const char* postData = (const char*)tokenRequestBody;
        long cdata = (long)strlen(postData);
        LPSAFEARRAY psaHunk = ::SafeArrayCreateVectorEx(VT_UI1, 0, cdata, NULL);
        for (long k = 0; k < cdata; k++)
        {
            BYTE ch = (BYTE)postData[k];
            ::SafeArrayPutElement(psaHunk, &k, &ch);
        }

        _variant_t requestBuffer;
        requestBuffer.vt = (VT_ARRAY | VT_UI1);
        requestBuffer.parray = psaHunk;

        _variant_t async(true);

        httpRequest->setOption((MSXML2::SERVERXMLHTTP_OPTION)2, 13056);
        httpRequest->open(L"POST", _bstr_t(tokenUri), async, vtMissing, vtMissing);
        httpRequest->setRequestHeader(L"Content-Type", L"application/x-www-form-urlencoded");
        httpRequest->send(requestBuffer);

        while (httpRequest->readyState != 4) {
            httpRequest->waitForResponse(1);
        }

        long status = httpRequest->status;
        responseText = httpRequest->responseText;

        if (status < 200 || status >= 300)
        {
            printf("Failed to get access token from server: %d %s\n", status, (const char*)responseText);
        }

        return responseText;
    }
    catch (_com_error &ep)
    {
        printf("Failed to get access token: %s\n", (const char*)ep.Description());
    }

    return responseText;
}

bool EASendMail::DoOauthAndSendEmail()
{
    QFile file("email_credentials.txt");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QString email_user = "", email_token = "";
        QString text = file.readAll();
        QStringList list = text.split(" | ");
        if (list.size() >= 2) {
            email_user = text.split(" | ")[0];
            email_token = text.split(" | ")[1];
        }
        SYSTEM->email_user = email_user;
        SYSTEM->email_token = email_token;
        file.close();
    }

    if(SYSTEM->email_user.length() == 0 && SYSTEM->email_token.length() == 0) {
        IHttpListenerPtr httpListener = NULL;
        httpListener.CreateInstance(__uuidof(EASendMailObjLib::HttpListener));

        // Creates a redirect URI using an available port on the loopback address.
        if (httpListener->Create("127.0.0.1", 0) == VARIANT_FALSE)
        {
            printf("Failed to listen on %s\n", (const char*)httpListener->GetLastError());
            return false;
        }

        char szUri[MAX_PATH + 1];
        sprintf_s(szUri, MAX_PATH, "http://127.0.0.1:%d", httpListener->ListenPort);
        printf("listen on %s ...\n", szUri);

        // Creates the OAuth 2.0 authorization request.
        _bstr_t authorizationRequest = authUri;
        authorizationRequest += "?response_type=code&scope=";
        authorizationRequest += scope;
        authorizationRequest += "&redirect_uri=";
        authorizationRequest += szUri;
        authorizationRequest += "&client_id=";
        authorizationRequest += clientID;
        authorizationRequest += "&project_id=";
        authorizationRequest += projectId;
        authorizationRequest += "&auth_provider_x509_cert_url=";
        authorizationRequest += auth_provider_x509_cert_url;

        // Opens request in the browser.
        IBrowserUiPtr browserUi = NULL;
        browserUi.CreateInstance(__uuidof(EASendMailObjLib::BrowserUi));
        browserUi->OpenUrl(authorizationRequest);

        // Waits for the OAuth authorization response.
        if (httpListener->GetRequestUrl(-1) == VARIANT_FALSE)
        {
            return false;
        }

        // Brings the Console to Focus.
        SetForegroundWindow(GetConsoleWindow());

        // Send response and stop http listener.
        httpListener->SendResponse(_bstr_t("200"),
            _bstr_t("text/html; charset=utf-8"),
            "<html><head></head><body>Please return to the app and close current window.</body></html>");

        httpListener->Close();

        _bstr_t requestUri = httpListener->RequestUrl;
        qDebug()<<"RequestUri: %s\n" << (const char*)requestUri;

        // Checks for errors.
        _bstr_t error = ParseParameter((const char*)requestUri, "error=");
        if (error.length())
        {
            qDebug()<<"OAuth authorization error: %s\n" << (const char*)error;
            return false;
        }

        // Check authorization code
        _bstr_t code = ParseParameter((const char*)requestUri, "code=");
        if (code.length() == 0)
        {
            qDebug()<<"Malformed authorization response: %s\n"<<(const char*)requestUri;
            return false;
        }

        printf("\nAuthorization code: %s\n", (const char*)code);

        _bstr_t responseText = RequestAccessToken((const char*)code, szUri);
        qDebug()<<"%s\n"<<(const char*)responseText;

        IOAuthResponseParserPtr parser = NULL;
        parser.CreateInstance(__uuidof(EASendMailObjLib::OAuthResponseParser));
        parser->Load(responseText);

        _bstr_t user = parser->EmailInIdToken;
        _bstr_t accessToken = parser->AccessToken;

        if (accessToken.length() == 0)
        {
            qDebug()<<"Failed to request access token, return!\n";
            return false;
        }

        qDebug()<<"User: %s\n"<<(const char*)user;
        qDebug()<<"AccessToken: %s\n"<<(const char*)accessToken;

        QFile file("email_credentials.txt");

        if (!file.remove()) {

        }

        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {

        }

        QTextStream out(&file);
        out << (char *)user << " | " << (char *)accessToken;
        SYSTEM->email_user = user;
        SYSTEM->email_token = accessToken;
        file.close();
    }

    if (SendMailWithXOAUTH2((const char*)SYSTEM->email_user.toStdString().c_str()
                               , (const char*)SYSTEM->email_token.toStdString().c_str())) {
        return true;
    } else {
        QFile file("email_credentials.txt");

        if (!file.remove()) {

        }
    }
}
