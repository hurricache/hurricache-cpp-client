//
// TLS-конфигурация клиента HurriCache — построение gRPC channel credentials.
//
#include <tls_config.hxx>

#include <grpcpp/security/tls_certificate_provider.h>
#include <grpcpp/security/tls_certificate_verifier.h>
#include <grpcpp/security/tls_credentials_options.h>

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace {

std::string readFile(const std::string &path) {
    std::ifstream f(path, std::ios::binary);
    if (!f) {
        throw std::runtime_error("TLS: cannot open file '" + path + "'");
    }
    std::ostringstream ss;
    ss << f.rdbuf();
    std::string content = ss.str();
    if (content.empty()) {
        throw std::runtime_error("TLS: file '" + path + "' is empty");
    }
    return content;
}

} // namespace

std::shared_ptr<grpc::ChannelCredentials> MakeTlsChannelCredentials(const TlsConfig &tls) {
    if (!tls.enabled()) {
        return grpc::InsecureChannelCredentials();
    }
    if (tls.cert_file.empty() != tls.key_file.empty()) {
        throw std::runtime_error("TLS: cert_file and key_file must be set together");
    }

    grpc::experimental::TlsChannelCredentialsOptions options;

    if (tls.ca_file.empty()) {
        // CA не задан — только шифрование, без верификации сервера
        options.set_verify_server_certs(false);
    } else {
        // Верификация цепочки сервера по нашему CA без проверки hostname:
        // NoOpCertificateVerifier отключает только проверку имени,
        // криптографическую проверку цепочки выполняет ядро gRPC.
        auto roots = std::make_shared<grpc::experimental::InMemoryCertificateProvider>();
        auto status = roots->UpdateRoot(readFile(tls.ca_file));
        if (!status.ok()) {
            throw std::runtime_error("TLS: invalid CA file '" + tls.ca_file + "': " +
                                     std::string(status.message()));
        }
        options.set_root_certificate_provider(roots);
        options.set_certificate_verifier(std::make_shared<grpc::experimental::NoOpCertificateVerifier>());
        // check_call_host отключаем: per-call проверка authority против CN/SAN
        // не применима при custom verifier (self-signed с CN != IP).
        options.set_check_call_host(false);
    }

    if (!tls.cert_file.empty()) {
        auto identity = std::make_shared<grpc::experimental::InMemoryCertificateProvider>();
        grpc::experimental::IdentityKeyCertPair pair{readFile(tls.key_file), readFile(tls.cert_file)};
        auto status = identity->UpdateIdentityKeyCertPair({pair});
        if (!status.ok()) {
            throw std::runtime_error("TLS: invalid client cert/key pair: " + std::string(status.message()));
        }
        options.set_identity_certificate_provider(identity);
    }

    return grpc::experimental::TlsCredentials(options);
}
