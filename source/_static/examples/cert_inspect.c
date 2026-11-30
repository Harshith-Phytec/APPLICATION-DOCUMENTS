#include <stdio.h>
#include <openssl/pem.h>
#include <openssl/x509.h>

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s cert.pem\n", argv[0]);
        return 2;
    }
    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("fopen");
        return 1;
    }
    X509 *cert = PEM_read_X509(file, NULL, NULL, NULL);
    fclose(file);
    if (!cert) {
        fputs("Invalid PEM X.509 certificate\n", stderr);
        return 1;
    }
    BIO *output = BIO_new_fp(stdout, BIO_NOCLOSE);
    int ok = output && BIO_puts(output, "Subject: ") > 0
        && X509_NAME_print_ex(output, X509_get_subject_name(cert),
                              0, XN_FLAG_ONELINE) >= 0
        && BIO_puts(output, "\nNot before: ") > 0
        && ASN1_TIME_print(output, X509_get0_notBefore(cert)) == 1
        && BIO_puts(output, "\nNot after:  ") > 0
        && ASN1_TIME_print(output, X509_get0_notAfter(cert)) == 1
        && BIO_puts(output, "\n") > 0;
    BIO_free(output);
    X509_free(cert);
    return ok ? 0 : 1;
}
