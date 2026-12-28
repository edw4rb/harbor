// SPDX-FileCopyrightText: 2026 Harbor private Jamboree build contributors
// SPDX-License-Identifier: AGPL-3.0-only

// Modified build: Super Mario Party Jamboree's own game server is a privately run openpak/npln.
// Accounts, friends and every other name still go to OpenPak through the signed network profile.
// Use an unmodified Harbor for other games.

#pragma once

#include <string_view>

namespace OpenPak::PrivateJamboree {

inline constexpr unsigned long long TitleId = 0x0100965017338000ULL;
inline constexpr std::string_view Address = "82.70.73.149";

/// The game server, and the host its attachment uploads are sent to.
constexpr bool IsPrivateHost(std::string_view host) {
    return host == "t-adf89f68-lp1.lp1.t.npln.srv.nintendo.net" ||
           host == "web-lp1.share.srv.nintendo.net";
}

/// Public certificate. Its name constraints allow only the two hosts and the address above.
inline constexpr std::string_view CaPem = R"PEM(-----BEGIN CERTIFICATE-----
MIIEnjCCAwagAwIBAgIUOgQdtJKM+UF7s2v2y6GJbTE+3NcwDQYJKoZIhvcNAQEL
BQAwHjEcMBoGA1UEAwwTUHJpdmF0ZSBKYW1ib3JlZSBDQTAeFw0yNjEyMjcyMzU2
NTlaFw0yOTEyMjYyMzU2NTlaMB4xHDAaBgNVBAMME1ByaXZhdGUgSmFtYm9yZWUg
Q0EwggGiMA0GCSqGSIb3DQEBAQUAA4IBjwAwggGKAoIBgQCQ/R3jv02IQoPhU785
lg40F4u/gnxcpD4h/dLb3BpUAjcEji8k8Lc8E5+aItdRsEWLg4eFc4FQclE4ESPL
T5TEkxfqIaN74A445zsRH5h5MTZlpw6oQG6xjT3eZjyolceibEeGWwLbd/OIOmro
TFBXi2Cfcc/LNHRe+VdoRuAuATlVGmIx9+RILWNDYnuIss5c01FNXtd8SbRfB8RD
e036l9u+3VC/UbfpwFMtb008Q/ZwQVh/GAI0o7hc4zmBFBzxJyRrbGirXF9RWTcW
kNggo9GQ/vi4oaFSi7OKsDfvWRTFHXMp/aRHlRDCozbglHUj1OzJNaGuEaSpk/Dn
dxVXL1RnF7aZjS3f5DbJxmjP2yLPH68c0I4X8iOx1bJ8t/mYSug5drSAvSbsQy7x
x3dz1M8JC9dbmAFZM0zcRf6YSSnrAgwVXN02lyP6eiI7o71pKwh6Yaio1zcACiJl
durRFEWd6ulJfdD5vfLb7Tai2yuwrxSIslk22UFT6IBPrr0CAwEAAaOB0zCB0DAd
BgNVHQ4EFgQUtZven9gWpBAnlzwzLnClqEy41bEwHwYDVR0jBBgwFoAUtZven9gW
pBAnlzwzLnClqEy41bEwEgYDVR0TAQH/BAgwBgEB/wIBADAOBgNVHQ8BAf8EBAMC
AgQwagYDVR0eAQH/BGAwXqBcMCyCKnQtYWRmODlmNjgtbHAxLmxwMS50Lm5wbG4u
c3J2Lm5pbnRlbmRvLm5ldDAggh53ZWItbHAxLnNoYXJlLnNydi5uaW50ZW5kby5u
ZXQwCocIUkZJlf////8wDQYJKoZIhvcNAQELBQADggGBAIfBQ6m4OJ1keZ6mvU0j
klL0GClXUKH930k+ZUywQqTg1r9pQeLfxxbWEMxDYeWSP0jH108MskIRN2/Jz3u0
MLpdWYtGSyVoVjvhlvz0pOKZ6+7q0+9+0edcA1oXKtNj+hapBjTwBOvtSbHuk19o
icCQnclxETaidi1HPtpvzE8W8jcmr5hO5hTVD6JBWqSwcq5ass66W2viEEqlsbzS
l8iySQ564CsZcZu0I8uROQGQtoE8dO/xlaEFa2t1AMd0PJGuUhR2qWuJCyZP7qhh
xMgyBWooVj/gXaVGI8awJvebneZIEeqhv/51+tkEQX9xviQ3YuvQK+w0Is4TKPEz
XiPd11MY14G8LHJhi7dGttv+yPiWLV6IjxdvDrKX5nuaAIJUH1A5WSJ2Z2EI6IDX
052Hr1Q0gCgUj/DAbHnyM8dFZYJ+0BuvkEkLqG3S/rxQsZP5H9J/O+702lpeyvKi
/WoZkddJllNUuedRocNqLxkEo57+uzTI1pH9ckVYXuoabw==
-----END CERTIFICATE-----
)PEM";

} // namespace OpenPak::PrivateJamboree
