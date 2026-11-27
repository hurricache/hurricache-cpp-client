//
// TLS-конфигурация клиента HurriCache.
//
// Семантика зеркалит серверную (см. серверный конфиг, секция tls):
//  - пустой TlsConfig -> plaintext, поведение как раньше;
//  - ca_file задан -> цепочка сервера проверяется по этому CA, hostname
//    (CN/SAN) НЕ проверяется (self-signed/внутренний CA);
//  - ca_file не задан -> только шифрование, сервер не верифицируется;
//  - cert_file+key_file -> клиентский сертификат для mTLS (обязателен, если
//    на сервере в tls-секции задан ca).
//
#ifndef HURRICACHE_CPP_CLIENT_TLS_CONFIG_HXX
#define HURRICACHE_CPP_CLIENT_TLS_CONFIG_HXX

#include <grpcpp/security/credentials.h>
#include <memory>
#include <string>

struct TlsConfig {
    std::string ca_file;   // PEM корневой CA для верификации сервера
    std::string cert_file; // PEM клиентский сертификат (mTLS)
    std::string key_file;  // PEM приватный ключ клиента (mTLS)

    // TLS включён, если задан ca_file (верификация) или пара cert/key (mTLS)
    [[nodiscard]] bool enabled() const { return !ca_file.empty() || !cert_file.empty(); }
};

// Строит channel credentials по TlsConfig.
// Возвращает InsecureChannelCredentials, если TLS выключен.
// Бросает std::runtime_error при нечитаемых/невалидных файлах.
std::shared_ptr<grpc::ChannelCredentials> MakeTlsChannelCredentials(const TlsConfig &tls);

#endif //HURRICACHE_CPP_CLIENT_TLS_CONFIG_HXX
