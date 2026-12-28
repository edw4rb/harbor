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

/// Public certificate. Its name constraints allow only NPLN hosts, the
/// upload host and the address above (rooms are dialled as gamesync.npln.nintendo.net).
inline constexpr std::string_view CaPem = R"PEM(-----BEGIN CERTIFICATE-----
MIIEnjCCAwagAwIBAgIUQg6h11RTuS3u79IMzzn5yTV+oDQwDQYJKoZIhvcNAQEL
BQAwHjEcMBoGA1UEAwwTUHJpdmF0ZSBKYW1ib3JlZSBDQTAeFw0yNjEyMjgxMTIw
NDdaFw0yOTEyMjcxMTIwNDdaMB4xHDAaBgNVBAMME1ByaXZhdGUgSmFtYm9yZWUg
Q0EwggGiMA0GCSqGSIb3DQEBAQUAA4IBjwAwggGKAoIBgQCNAplLqCqXZ7yfBDma
PEpJPtROVqcWED9E2l7jXF0EA1mu1hzmewjjNbembOOJM2WdW5wBi5Y+FNnEulTv
p9DtQGiqC5oyQCPj/tU5NFCMJOQAt3Zq5rRB7/8BN9KNafBqLIfuIOVg7o77n5TT
yiHW8yPdWP65EkLMOG8KjFC7v4Sm7O7hbkwvdYH96Hdbr9Q+o50wM9tmZJlzyPiV
F9sJmfgz88nb8aOh6iOzzozUdPSB2C74InhR8qRySZ6lBZgBvV0RxN7yDL/sYFEt
7s6eqdbAtcHpmMEt+fiEZcEc8p6sOxzQBtC/Ft8snqWrSe45iGs35kSu4+AIVEZe
Jg0IzZ+j+cT53+P2mYH8TJeprnn1ro3Ef7vYcNJKBz73cyMniNwrkpBXdiUTBFPA
5jTtIGRwRo652EF+xHA8fLvJyHhnx8G+l8yvfqLDXnC5VlJe6atG+xZZ/2090Hx9
ig1AG74Jex/WyfYHZe6Md0ES2z13DK9gsi0eTyQF700rATkCAwEAAaOB0zCB0DAd
BgNVHQ4EFgQU7pEz8Rw6+M4cCYggPMD/Gpva2RswHwYDVR0jBBgwFoAU7pEz8Rw6
+M4cCYggPMD/Gpva2RswEgYDVR0TAQH/BAgwBgEB/wIBADAOBgNVHQ8BAf8EBAMC
AgQwagYDVR0eAQH/BGAwXqBcMBeCFW5wbG4uc3J2Lm5pbnRlbmRvLm5ldDATghFu
cGxuLm5pbnRlbmRvLm5ldDAggh53ZWItbHAxLnNoYXJlLnNydi5uaW50ZW5kby5u
ZXQwCocIUkZJlf////8wDQYJKoZIhvcNAQELBQADggGBAA20zHgozlxKUDk61MKo
vj6H/Seo7E6jHgm5ME9otjtYRVSxtHoGQwOIq9CCmCx74JqLGfJ/1AfGPWhXhpic
qD9JT/Bz8NkfAVBTzHiwyMLoNZY8bNHBLNw2z69AtlBxPtG0qoR2sI7bUwGhSACs
SOJq8iF6TCadBbZqNndeO5HVuXvl0N8wzAHoDJBld3cHF78xAunCt12LAMjhKJkP
qjx3pFPMnLPROIojZdBGHDhCTE+xeuspJwHwgQDKD+1Xe/w4g33sSp/F3p1Xn5AY
bDVr0JyMj+uBPR7MVzRBYJinM6BekH72b+TEbM7MzXjrceQRyl/++sqn33ID/9Ok
GCJB5gspUoBS0cPgQxFwfoP9nVco6jbOKuLc9fn0emGKOvMHE1fVwgCEfQs6B7zy
hdevZdMOY3/+ThQPYMG6VuJXfwdvZxvaq5c2r9fBnpqixb9qmKzDoKZSRTm6mMg1
eWNJ+8jay7RZf5ms6kywV9TLOzE+e9u/IrdTDcjmTHFvAQ==
-----END CERTIFICATE-----
)PEM";

} // namespace OpenPak::PrivateJamboree
