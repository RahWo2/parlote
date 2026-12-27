# Third-party licenses

`Parlote.exe` contains the components below. Each one keeps its own license.

| Component | Role | License |
|---|---|---|
| [whisper.cpp and ggml](https://github.com/ggml-org/whisper.cpp) | Transcription | MIT, Copyright (c) 2023-2026 The ggml authors |
| [Silero VAD](https://github.com/snakers4/silero-vad) | Speech detection | MIT, Copyright (c) 2020-present Silero Team |
| [cpp-httplib](https://github.com/yhirose/cpp-httplib) | Local server for the window | MIT, Copyright (c) 2025 Yuji Hirose |
| [JSON for Modern C++](https://github.com/nlohmann/json) | Reading data | MIT, Copyright (c) 2013-2022 Niels Lohmann |
| [Bricolage Grotesque](https://github.com/ateliertriay/bricolage) | Interface font | SIL OFL 1.1, Copyright 2022 The Bricolage Grotesque Project Authors |
| [Literata](https://github.com/googlefonts/literata) | Text font | SIL OFL 1.1, Copyright 2017 The Literata Project Authors |
| [serenity](https://github.com/serenity-rs/serenity), [songbird](https://github.com/serenity-rs/songbird), [davey](https://github.com/Snazzah/davey) and 354 other Rust crates | Discord bot | See [Discord bot](#discord-bot) |
| [Opus](https://opus-codec.org) | Decoding Discord audio | BSD 3-Clause, see [Other license texts](#other-license-texts) |

OpenAI's [Whisper](https://github.com/openai/whisper) model (MIT) is not in the app: it is downloaded on first launch.
The app is compiled with MinGW-w64, GCC and Rust, whose runtime libraries are included.

`songbird` is a modified copy. Its source, with the changes, is in [bot/songbird](bot/songbird). The crates under MPL-2.0 are not modified: their source is available from the links in the table.

## Discord bot

| Crate | License | Copyright |
|---|---|---|
| [adler2](https://crates.io/crates/adler2/2.0.1) 2.0.1 | MIT | Copyright (C) Jonas Schievink <jonasschievink@gmail.com> |
| [aead](https://crates.io/crates/aead/0.5.2) 0.5.2 | MIT | Copyright (c) 2019 The RustCrypto Project Developers; Copyright (c) 2019 MobileCoin, LLC |
| [aes](https://crates.io/crates/aes/0.8.4) 0.8.4 | MIT | Copyright (c) 2018 Artyom Pavlov |
| [aes-gcm](https://crates.io/crates/aes-gcm/0.10.3) 0.10.3 | MIT | Copyright (c) 2019 The RustCrypto Project Developers |
| [aho-corasick](https://crates.io/crates/aho-corasick/1.1.5) 1.1.5 | MIT | Copyright (c) 2015 Andrew Gallant |
| [arrayvec](https://crates.io/crates/arrayvec/0.7.9) 0.7.9 | MIT | Copyright (c) Ulrik Sverdrup "bluss" 2015-2023 |
| [async-trait](https://crates.io/crates/async-trait/0.1.95) 0.1.95 | MIT | by David Tolnay |
| [atomic-waker](https://crates.io/crates/atomic-waker/1.1.2) 1.1.2 | MIT | Copyright (c) 2016 Alex Crichton; Copyright (c) 2017 The Tokio Authors |
| [base16ct](https://crates.io/crates/base16ct/0.2.0) 0.2.0 | MIT | Copyright (c) 2014 Steve "Sc00bz" Thomas (steve at tobtu dot com); Copyright (c) 2022 The RustCrypto Project Developers |
| [base64](https://crates.io/crates/base64/0.22.1) 0.22.1 | MIT | Copyright (c) 2015 Alice Maz |
| [base64](https://crates.io/crates/base64/0.23.1) 0.23.1 | MIT | Copyright (c) 2025 Alice Maz, Marshall Pierce |
| [base64ct](https://crates.io/crates/base64ct/1.8.3) 1.8.3 | MIT | Copyright (c) 2014 Steve "Sc00bz" Thomas (steve at tobtu dot com); Copyright (c) 2021-2025 The RustCrypto Project Developers |
| [bitflags](https://crates.io/crates/bitflags/1.3.2) 1.3.2 | MIT | Copyright (c) 2014 The Rust Project Developers |
| [bitflags](https://crates.io/crates/bitflags/2.13.2) 2.13.2 | MIT | Copyright (c) 2014 The Rust Project Developers |
| [block-buffer](https://crates.io/crates/block-buffer/0.10.4) 0.10.4 | MIT | Copyright (c) 2018-2019 The RustCrypto Project Developers |
| [bytemuck](https://crates.io/crates/bytemuck/1.25.2) 1.25.2 | MIT | Copyright (c) 2019 Daniel "Lokathor" Gee. |
| [byteorder](https://crates.io/crates/byteorder/1.5.1) 1.5.1 | MIT | Copyright (c) 2015 Andrew Gallant |
| [bytes](https://crates.io/crates/bytes/1.12.2) 1.12.2 | MIT | Copyright (c) 2018 Carl Lerche |
| [cfg-if](https://crates.io/crates/cfg-if/1.0.5) 1.0.5 | MIT | Copyright (c) 2014 Alex Crichton |
| [chacha20](https://crates.io/crates/chacha20/0.10.2) 0.10.2 | MIT | Copyright (c) 2019-2026 The RustCrypto Project Developers |
| [chacha20](https://crates.io/crates/chacha20/0.9.1) 0.9.1 | MIT | Copyright (c) 2019-2023 The RustCrypto Project Developers |
| [chacha20poly1305](https://crates.io/crates/chacha20poly1305/0.10.1) 0.10.1 | MIT | Copyright (c) 2019 The RustCrypto Project Developers |
| [chrono](https://crates.io/crates/chrono/0.4.46) 0.4.46 | MIT | Copyright (c) 2014, Kang Seonghoon. |
| [cipher](https://crates.io/crates/cipher/0.4.4) 0.4.4 | MIT | Copyright (c) 2016-2020 RustCrypto Developers |
| [const-oid](https://crates.io/crates/const-oid/0.9.6) 0.9.6 | MIT | Copyright (c) 2020-2022 The RustCrypto Project Developers |
| [convert_case](https://crates.io/crates/convert_case/0.4.0) 0.4.0 | MIT | by David Purdum |
| [core_detect](https://crates.io/crates/core_detect/1.0.0) 1.0.0 | MIT | Copyright (c) 2017-2020 The Rust Project Developers |
| [cpufeatures](https://crates.io/crates/cpufeatures/0.2.17) 0.2.17 | MIT | Copyright (c) 2020-2025 The RustCrypto Project Developers |
| [cpufeatures](https://crates.io/crates/cpufeatures/0.3.2) 0.3.2 | MIT | Copyright (c) 2020-2026 The RustCrypto Project Developers |
| [crc32fast](https://crates.io/crates/crc32fast/1.5.6) 1.5.6 | MIT | Copyright (c) 2018 Sam Rijs, Alex Crichton and contributors |
| [crossbeam-channel](https://crates.io/crates/crossbeam-channel/0.5.17) 0.5.17 | MIT | Copyright (c) 2019 The Crossbeam Project Developers; Copyright (c) 2009 The Go Authors. All rights reserved. |
| [crossbeam-deque](https://crates.io/crates/crossbeam-deque/0.8.8) 0.8.8 | MIT | Copyright (c) 2019 The Crossbeam Project Developers |
| [crossbeam-epoch](https://crates.io/crates/crossbeam-epoch/0.9.21) 0.9.21 | MIT | Copyright (c) 2019 The Crossbeam Project Developers |
| [crossbeam-utils](https://crates.io/crates/crossbeam-utils/0.8.23) 0.8.23 | MIT | Copyright (c) 2019 The Crossbeam Project Developers |
| [crypto-bigint](https://crates.io/crates/crypto-bigint/0.5.5) 0.5.5 | MIT | Copyright (c) 2021 The RustCrypto Project Developers |
| [crypto-common](https://crates.io/crates/crypto-common/0.1.7) 0.1.7 | MIT | Copyright (c) 2021 RustCrypto Developers |
| [ctr](https://crates.io/crates/ctr/0.9.2) 0.9.2 | MIT | Copyright (c) 2018-2022 RustCrypto Developers; Copyright (c) 2018 Artyom Pavlov |
| [curve25519-dalek](https://crates.io/crates/curve25519-dalek/4.1.3) 4.1.3 | BSD-3-Clause | Copyright (c) 2016-2021 isis agora lovecruft. All rights reserved.; Copyright (c) 2016-2021 Henry de Valence. All rights reserved.; Copyright (c) 2012 The Go Authors. All rights reserved. |
| [curve25519-dalek-derive](https://crates.io/crates/curve25519-dalek-derive/0.1.1) 0.1.1 | MIT | the curve25519-dalek-derive authors |
| [darling](https://crates.io/crates/darling/0.10.2) 0.10.2 | MIT | Copyright (c) 2017 Ted Driggs |
| [darling_core](https://crates.io/crates/darling_core/0.10.2) 0.10.2 | MIT | Copyright (c) 2017 Ted Driggs |
| [darling_macro](https://crates.io/crates/darling_macro/0.10.2) 0.10.2 | MIT | Copyright (c) 2017 Ted Driggs |
| [dashmap](https://crates.io/crates/dashmap/5.5.3) 5.5.3 | MIT | Copyright (c) 2019 Acrimon |
| [dashmap](https://crates.io/crates/dashmap/6.2.1) 6.2.1 | MIT | Copyright (c) 2019 Acrimon |
| [data-encoding](https://crates.io/crates/data-encoding/2.11.1) 2.11.1 | MIT | Copyright (c) 2015-2020 Julien Cretin; Copyright (c) 2017-2020 Google Inc. |
| [davey](https://crates.io/crates/davey/0.1.5) 0.1.5 | MIT | by Snazzah |
| [der](https://crates.io/crates/der/0.7.10) 0.7.10 | MIT | Copyright (c) 2020-2023 The RustCrypto Project Developers |
| [deranged](https://crates.io/crates/deranged/0.5.9) 0.5.9 | MIT | Copyright 2024 Jacob Pratt et al.; Copyright (c) 2024 Jacob Pratt et al. |
| [derivative](https://crates.io/crates/derivative/2.2.0) 2.2.0 | MIT | Copyright (c) 2016 Martin Carton |
| [derive_builder](https://crates.io/crates/derive_builder/0.9.0) 0.9.0 | MIT | Copyright (c) 2016 rust-derive-builder contributors |
| [derive_builder_core](https://crates.io/crates/derive_builder_core/0.9.0) 0.9.0 | MIT | Copyright (c) 2016 rust-derive-builder contributors |
| [derive_more](https://crates.io/crates/derive_more/0.99.20) 0.99.20 | MIT | Copyright (c) 2016 Jelte Fennema |
| [digest](https://crates.io/crates/digest/0.10.7) 0.10.7 | MIT | Copyright (c) 2017 Artyom Pavlov |
| [discortp](https://crates.io/crates/discortp/0.6.0) 0.6.0 | ISC | Copyright (c) 2020, Kyle Simpson ([kyleandrew.simpson@gmail.com](mailto:kyleandrew.simpson@gmail.com)). |
| [displaydoc](https://crates.io/crates/displaydoc/0.2.7) 0.2.7 | MIT | by Jane Lusby |
| [ecdsa](https://crates.io/crates/ecdsa/0.16.9) 0.16.9 | MIT | Copyright 2018-2022 RustCrypto Developers; Copyright (c) 2018-2022 RustCrypto Developers |
| [ed25519](https://crates.io/crates/ed25519/2.2.3) 2.2.3 | MIT | Copyright 2018-2022 RustCrypto Developers; Copyright (c) 2018-2023 RustCrypto Developers |
| [ed25519-dalek](https://crates.io/crates/ed25519-dalek/2.2.0) 2.2.0 | BSD-3-Clause | Copyright (c) 2017-2019 isis agora lovecruft. All rights reserved. |
| [either](https://crates.io/crates/either/1.19.0) 1.19.0 | MIT | Copyright (c) 2015 |
| [elliptic-curve](https://crates.io/crates/elliptic-curve/0.13.8) 0.13.8 | MIT | Copyright (c) 2020-2022 RustCrypto Developers |
| [encoding_rs](https://crates.io/crates/encoding_rs/0.8.44) 0.8.44 | (Apache-2.0 OR MIT) AND BSD-3-Clause | Copyright © WHATWG (Apple, Google, Mozilla, Microsoft). |
| [enum-map](https://crates.io/crates/enum-map/2.7.3) 2.7.3 | MIT | by Kamila Borowska |
| [enum-map-derive](https://crates.io/crates/enum-map-derive/0.17.0) 0.17.0 | MIT | by Kamila Borowska |
| [fastrand](https://crates.io/crates/fastrand/2.5.0) 2.5.0 | MIT | by Stjepan Glavina |
| [ff](https://crates.io/crates/ff/0.13.1) 0.13.1 | MIT | Copyright (c) 2017 Sean Bowe |
| [flate2](https://crates.io/crates/flate2/1.1.11) 1.1.11 | MIT | Copyright (c) 2014-2026 Alex Crichton |
| [flume](https://crates.io/crates/flume/0.11.1) 0.11.1 | MIT | by Joshua Barretto |
| [fluvio-wasm-timer](https://crates.io/crates/fluvio-wasm-timer/0.2.5) 0.2.5 | MIT | Copyright 2019 Pierre Krieger; Copyright (c) 2019 Tokio Contributors |
| [fnv](https://crates.io/crates/fnv/1.0.7) 1.0.7 | MIT | Copyright (c) 2017 Contributors |
| [form_urlencoded](https://crates.io/crates/form_urlencoded/1.2.3) 1.2.3 | MIT | Copyright (c) 2013-2016 The rust-url developers |
| [from_map](https://crates.io/crates/from_map/0.1.0) 0.1.0 | MIT | by Luro02 |
| [futures](https://crates.io/crates/futures/0.3.34) 0.3.34 | MIT | Copyright (c) 2016 Alex Crichton; Copyright (c) 2017 The Tokio Authors |
| [futures-channel](https://crates.io/crates/futures-channel/0.3.34) 0.3.34 | MIT | Copyright (c) 2016 Alex Crichton; Copyright (c) 2017 The Tokio Authors |
| [futures-core](https://crates.io/crates/futures-core/0.3.34) 0.3.34 | MIT | Copyright (c) 2016 Alex Crichton; Copyright (c) 2017 The Tokio Authors |
| [futures-executor](https://crates.io/crates/futures-executor/0.3.34) 0.3.34 | MIT | Copyright (c) 2016 Alex Crichton; Copyright (c) 2017 The Tokio Authors |
| [futures-io](https://crates.io/crates/futures-io/0.3.34) 0.3.34 | MIT | Copyright (c) 2016 Alex Crichton; Copyright (c) 2017 The Tokio Authors |
| [futures-macro](https://crates.io/crates/futures-macro/0.3.34) 0.3.34 | MIT | Copyright (c) 2016 Alex Crichton; Copyright (c) 2017 The Tokio Authors |
| [futures-sink](https://crates.io/crates/futures-sink/0.3.34) 0.3.34 | MIT | Copyright (c) 2016 Alex Crichton; Copyright (c) 2017 The Tokio Authors |
| [futures-task](https://crates.io/crates/futures-task/0.3.34) 0.3.34 | MIT | Copyright (c) 2016 Alex Crichton; Copyright (c) 2017 The Tokio Authors |
| [futures-util](https://crates.io/crates/futures-util/0.3.34) 0.3.34 | MIT | Copyright (c) 2016 Alex Crichton; Copyright (c) 2017 The Tokio Authors |
| [generic-array](https://crates.io/crates/generic-array/0.14.7) 0.14.7 | MIT | Copyright (c) 2015 Bartłomiej Kamiński |
| [getrandom](https://crates.io/crates/getrandom/0.2.17) 0.2.17 | MIT | Copyright (c) 2018-2024 The rust-random Project Developers; Copyright (c) 2014 The Rust Project Developers |
| [getrandom](https://crates.io/crates/getrandom/0.3.4) 0.3.4 | MIT | Copyright (c) 2018-2025 The rust-random Project Developers; Copyright (c) 2014 The Rust Project Developers |
| [getrandom](https://crates.io/crates/getrandom/0.4.4) 0.4.4 | MIT | Copyright (c) 2018-2026 The rust-random Project Developers; Copyright (c) 2014 The Rust Project Developers |
| [ghash](https://crates.io/crates/ghash/0.5.1) 0.5.1 | MIT | Copyright (c) 2019 RustCrypto Developers |
| [group](https://crates.io/crates/group/0.13.0) 0.13.0 | MIT | by Sean Bowe, Jack Grigg |
| [hashbrown](https://crates.io/crates/hashbrown/0.14.5) 0.14.5 | MIT | Copyright (c) 2016 Amanieu d'Antras |
| [hashmap_derive](https://crates.io/crates/hashmap_derive/0.1.0) 0.1.0 | MIT | by Luro02 |
| [hax-lib](https://crates.io/crates/hax-lib/0.3.6) 0.3.6 | Apache-2.0 | by hax Authors |
| [hax-lib-macros](https://crates.io/crates/hax-lib-macros/0.3.6) 0.3.6 | Apache-2.0 | by hax Authors |
| [heck](https://crates.io/crates/heck/0.3.3) 0.3.3 | MIT | Copyright (c) 2015 The Rust Project Developers |
| [hex](https://crates.io/crates/hex/0.4.3) 0.4.3 | MIT | Copyright (c) 2013-2014 The Rust Project Developers.; Copyright (c) 2015-2020 The rust-hex Developers |
| [hex-literal](https://crates.io/crates/hex-literal/0.3.4) 0.3.4 | MIT | Copyright (c) 2018 Artyom Pavlov; Copyright (c) 2018 The RustCrypto Project Developers |
| [hkdf](https://crates.io/crates/hkdf/0.12.4) 0.12.4 | MIT | Copyright (c) 2015-2018 Vlad Filippov; Copyright (c) 2018-2021 RustCrypto Developers |
| [hls_m3u8](https://crates.io/crates/hls_m3u8/0.4.2) 0.4.2 | MIT | Copyright 2019 Takeru Ohta <phjgt308@gmail.com>; Copyright (c) 2018 Takeru Ohta <phjgt308@gmail.com> |
| [hmac](https://crates.io/crates/hmac/0.12.1) 0.12.1 | MIT | Copyright (c) 2017 Artyom Pavlov |
| [hpke-rs](https://crates.io/crates/hpke-rs/0.6.1) 0.6.1 | MPL-2.0 | by Franziskus Kiefer |
| [hpke-rs-crypto](https://crates.io/crates/hpke-rs-crypto/0.6.1) 0.6.1 | MPL-2.0 | by Franziskus Kiefer |
| [hpke-rs-libcrux](https://crates.io/crates/hpke-rs-libcrux/0.6.1) 0.6.1 | MPL-2.0 | by Franziskus Kiefer |
| [hpke-rs-rust-crypto](https://crates.io/crates/hpke-rs-rust-crypto/0.6.1) 0.6.1 | MPL-2.0 | by Franziskus Kiefer |
| [http](https://crates.io/crates/http/1.6.0) 1.6.0 | MIT | Copyright 2017 http-rs authors; Copyright (c) 2017 http-rs authors |
| [http-body](https://crates.io/crates/http-body/1.1.0) 1.1.0 | MIT | Copyright (c) 2019-2026 Sean McArthur & Hyper Contributors |
| [http-body-util](https://crates.io/crates/http-body-util/0.1.5) 0.1.5 | MIT | Copyright (c) 2019-2026 Sean McArthur & Hyper Contributors |
| [httparse](https://crates.io/crates/httparse/1.10.1) 1.10.1 | MIT | Copyright (c) 2015-2025 Sean McArthur |
| [hyper](https://crates.io/crates/hyper/1.13.1) 1.13.1 | MIT | Copyright (c) 2014-2026 Sean McArthur |
| [hyper-rustls](https://crates.io/crates/hyper-rustls/0.27.11) 0.27.11 | MIT | Copyright (c) 2016, Joseph Birr-Pixton <jpixton@gmail.com>; Copyright (c) 2016 Joseph Birr-Pixton <jpixton@gmail.com> |
| [hyper-util](https://crates.io/crates/hyper-util/0.1.22) 0.1.22 | MIT | Copyright (c) 2023-2025 Sean McArthur |
| [icu_collections](https://crates.io/crates/icu_collections/2.4.0) 2.4.0 | Unicode-3.0 | Copyright © 2020-2024 Unicode, Inc. |
| [icu_locale_core](https://crates.io/crates/icu_locale_core/2.4.0) 2.4.0 | Unicode-3.0 | Copyright © 2020-2024 Unicode, Inc. |
| [icu_normalizer](https://crates.io/crates/icu_normalizer/2.4.0) 2.4.0 | Unicode-3.0 | Copyright © 2020-2024 Unicode, Inc. |
| [icu_normalizer_data](https://crates.io/crates/icu_normalizer_data/2.4.0) 2.4.0 | Unicode-3.0 | Copyright © 2020-2024 Unicode, Inc. |
| [icu_properties](https://crates.io/crates/icu_properties/2.4.0) 2.4.0 | Unicode-3.0 | Copyright © 2020-2024 Unicode, Inc. |
| [icu_properties_data](https://crates.io/crates/icu_properties_data/2.4.0) 2.4.0 | Unicode-3.0 | Copyright © 2020-2024 Unicode, Inc. |
| [icu_provider](https://crates.io/crates/icu_provider/2.4.0) 2.4.0 | Unicode-3.0 | Copyright © 2020-2024 Unicode, Inc. |
| [ident_case](https://crates.io/crates/ident_case/1.0.1) 1.0.1 | MIT | by Ted Driggs |
| [idna](https://crates.io/crates/idna/1.1.0) 1.1.0 | MIT | Copyright (c) 2013-2025 The rust-url developers |
| [idna_adapter](https://crates.io/crates/idna_adapter/1.2.2) 1.2.2 | MIT | Copyright (c) The rust-url developers |
| [inout](https://crates.io/crates/inout/0.1.4) 0.1.4 | MIT | Copyright (c) 2022 The RustCrypto Project Developers; Copyright (c) 2022 Artyom Pavlov |
| [instant](https://crates.io/crates/instant/0.1.13) 0.1.13 | BSD-3-Clause | Copyright (c) 2019, Sébastien Crozet |
| [ipnet](https://crates.io/crates/ipnet/2.12.3) 2.12.3 | MIT | Copyright 2017 Juniper Networks, Inc. |
| [itoa](https://crates.io/crates/itoa/1.0.19) 1.0.19 | MIT | by David Tolnay |
| [k256](https://crates.io/crates/k256/0.13.4) 0.13.4 | MIT | Copyright (c) 2020-2024 RustCrypto Developers |
| [lazy_static](https://crates.io/crates/lazy_static/1.5.1) 1.5.1 | MIT | by Marvin Löbel |
| [libc](https://crates.io/crates/libc/0.2.192) 0.2.192 | MIT | Copyright (c) The Rust Project Developers |
| [libcrux-aead](https://crates.io/crates/libcrux-aead/0.0.7) 0.0.7 | Apache-2.0 | by Cryspen |
| [libcrux-aesgcm](https://crates.io/crates/libcrux-aesgcm/0.0.7) 0.0.7 | Apache-2.0 | by Cryspen |
| [libcrux-chacha20poly1305](https://crates.io/crates/libcrux-chacha20poly1305/0.0.7) 0.0.7 | Apache-2.0 | by Cryspen |
| [libcrux-curve25519](https://crates.io/crates/libcrux-curve25519/0.0.6) 0.0.6 | Apache-2.0 | by Cryspen |
| [libcrux-ecdh](https://crates.io/crates/libcrux-ecdh/0.0.6) 0.0.6 | Apache-2.0 | by Cryspen |
| [libcrux-hacl-rs](https://crates.io/crates/libcrux-hacl-rs/0.0.4) 0.0.4 | Apache-2.0 | by Cryspen |
| [libcrux-hkdf](https://crates.io/crates/libcrux-hkdf/0.0.6) 0.0.6 | Apache-2.0 | by Cryspen |
| [libcrux-hmac](https://crates.io/crates/libcrux-hmac/0.0.6) 0.0.6 | Apache-2.0 | by Cryspen |
| [libcrux-intrinsics](https://crates.io/crates/libcrux-intrinsics/0.0.6) 0.0.6 | Apache-2.0 | by Cryspen |
| [libcrux-kem](https://crates.io/crates/libcrux-kem/0.0.7) 0.0.7 | Apache-2.0 | by Cryspen |
| [libcrux-macros](https://crates.io/crates/libcrux-macros/0.0.3) 0.0.3 | Apache-2.0 | by Cryspen |
| [libcrux-ml-kem](https://crates.io/crates/libcrux-ml-kem/0.0.8) 0.0.8 | Apache-2.0 | by Cryspen |
| [libcrux-p256](https://crates.io/crates/libcrux-p256/0.0.6) 0.0.6 | Apache-2.0 | by Cryspen |
| [libcrux-platform](https://crates.io/crates/libcrux-platform/0.0.3) 0.0.3 | Apache-2.0 | by Cryspen |
| [libcrux-poly1305](https://crates.io/crates/libcrux-poly1305/0.0.5) 0.0.5 | Apache-2.0 | by Cryspen |
| [libcrux-secrets](https://crates.io/crates/libcrux-secrets/0.0.5) 0.0.5 | Apache-2.0 | by Cryspen |
| [libcrux-sha2](https://crates.io/crates/libcrux-sha2/0.0.6) 0.0.6 | Apache-2.0 | by Cryspen |
| [libcrux-sha3](https://crates.io/crates/libcrux-sha3/0.0.8) 0.0.8 | Apache-2.0 | by Cryspen |
| [libcrux-traits](https://crates.io/crates/libcrux-traits/0.0.6) 0.0.6 | Apache-2.0 | by Cryspen |
| [libopus_sys](https://crates.io/crates/libopus_sys/0.3.3) 0.3.3 | MIT | Copyright (c) 2024 nemurubaka; Copyright (c) 2019, Lakelezz |
| [litemap](https://crates.io/crates/litemap/0.8.3) 0.8.3 | Unicode-3.0 | Copyright © 2020-2024 Unicode, Inc. |
| [lock_api](https://crates.io/crates/lock_api/0.4.14) 0.4.14 | MIT | Copyright (c) 2016 The Rust Project Developers |
| [log](https://crates.io/crates/log/0.4.35) 0.4.35 | MIT | Copyright (c) 2014 The Rust Project Developers |
| [lru-slab](https://crates.io/crates/lru-slab/0.1.3) 0.1.3 | MIT | Copyright (c) 2024 The lru-slab Developers |
| [memchr](https://crates.io/crates/memchr/2.8.4) 2.8.4 | MIT | Copyright (c) 2015 Andrew Gallant |
| [mime](https://crates.io/crates/mime/0.3.18) 0.3.18 | MIT | Copyright (c) 2014 Sean McArthur |
| [mime_guess](https://crates.io/crates/mime_guess/2.0.5) 2.0.5 | MIT | Copyright (c) 2015 Austin Bonander |
| [miniz_oxide](https://crates.io/crates/miniz_oxide/0.9.1) 0.9.1 | MIT | Copyright 2013-2014 RAD Game Tools and Valve Software; Copyright 2010-2014 Rich Geldreich and Tenacious Software LLC; Copyright (c) 2017 Frommi; Copyright (c) 2017-2024 oyvindln |
| [mio](https://crates.io/crates/mio/1.2.6) 1.2.6 | MIT | Copyright (c) 2014 Carl Lerche and other MIO contributors |
| [multiversion_no_op](https://crates.io/crates/multiversion_no_op/1.0.0) 1.0.0 | MIT | by Henri Sivonen |
| [nanorand](https://crates.io/crates/nanorand/0.7.0) 0.7.0 | Zlib | Copyright (c) 2021 lucy |
| [no-std-net](https://crates.io/crates/no-std-net/0.6.0) 0.6.0 | MIT | Copyright (c) 2018 M@ |
| [nohash-hasher](https://crates.io/crates/nohash-hasher/0.2.0) 0.2.0 | MIT | Copyright 2018 Parity Technologies (UK) Ltd. |
| [nonmax](https://crates.io/crates/nonmax/0.5.5) 0.5.5 | MIT | Copyright (c) 2020 Lucien Greathouse |
| [num-complex](https://crates.io/crates/num-complex/0.4.6) 0.4.6 | MIT | Copyright (c) 2014 The Rust Project Developers |
| [num-conv](https://crates.io/crates/num-conv/0.2.2) 0.2.2 | MIT | Copyright (c) Jacob Pratt |
| [num-derive](https://crates.io/crates/num-derive/0.4.2) 0.4.2 | MIT | Copyright (c) 2014 The Rust Project Developers |
| [num-integer](https://crates.io/crates/num-integer/0.1.47) 0.1.47 | MIT | Copyright (c) 2014 The Rust Project Developers |
| [num-traits](https://crates.io/crates/num-traits/0.2.19) 0.2.19 | MIT | Copyright (c) 2014 The Rust Project Developers |
| [num_cpus](https://crates.io/crates/num_cpus/1.17.0) 1.17.0 | MIT | Copyright (c) 2015-2025 Sean McArthur |
| [once_cell](https://crates.io/crates/once_cell/1.21.4) 1.21.4 | MIT | by Aleksey Kladov |
| [opaque-debug](https://crates.io/crates/opaque-debug/0.3.1) 0.3.1 | MIT | Copyright (c) 2018-2024 The RustCrypto Project Developers |
| [openmls](https://crates.io/crates/openmls/0.8.3) 0.8.3 | MIT | by OpenMLS Authors |
| [openmls_basic_credential](https://crates.io/crates/openmls_basic_credential/0.5.0) 0.5.0 | MIT | by OpenMLS Authors |
| [openmls_memory_storage](https://crates.io/crates/openmls_memory_storage/0.5.0) 0.5.0 | MIT | by OpenMLS Authors |
| [openmls_rust_crypto](https://crates.io/crates/openmls_rust_crypto/0.5.1) 0.5.1 | MIT | by OpenMLS Authors |
| [openmls_traits](https://crates.io/crates/openmls_traits/0.5.0) 0.5.0 | MIT | by OpenMLS Authors |
| [opus2](https://crates.io/crates/opus2/0.4.0) 0.4.0 | MIT | Copyright (c) 2016 Tad Hardesty |
| [ordered-float](https://crates.io/crates/ordered-float/2.10.1) 2.10.1 | MIT | Copyright (c) 2015 Jonathan Reem |
| [p256](https://crates.io/crates/p256/0.13.2) 0.13.2 | MIT | Copyright (c) 2020-2023 RustCrypto Developers |
| [p384](https://crates.io/crates/p384/0.13.1) 0.13.1 | MIT | Copyright (c) 2020-2021 RustCrypto Developers |
| [parking_lot](https://crates.io/crates/parking_lot/0.11.2) 0.11.2 | MIT | Copyright (c) 2016 The Rust Project Developers |
| [parking_lot](https://crates.io/crates/parking_lot/0.12.5) 0.12.5 | MIT | Copyright (c) 2016 The Rust Project Developers |
| [parking_lot_core](https://crates.io/crates/parking_lot_core/0.8.6) 0.8.6 | MIT | Copyright (c) 2016 The Rust Project Developers |
| [parking_lot_core](https://crates.io/crates/parking_lot_core/0.9.12) 0.9.12 | MIT | Copyright (c) 2016 The Rust Project Developers |
| [patricia_tree](https://crates.io/crates/patricia_tree/0.8.0) 0.8.0 | MIT | Copyright (c) 2017 Takeru Ohta <phjgt308@gmail.com> |
| [pbkdf2](https://crates.io/crates/pbkdf2/0.12.2) 0.12.2 | MIT | Copyright (c) 2017 Artyom Pavlov; Copyright (c) 2018-2023 The RustCrypto Project Developers |
| [pem-rfc7468](https://crates.io/crates/pem-rfc7468/0.7.0) 0.7.0 | MIT | Copyright (c) 2021 The RustCrypto Project Developers |
| [percent-encoding](https://crates.io/crates/percent-encoding/2.3.2) 2.3.2 | MIT | Copyright (c) 2013-2025 The rust-url developers |
| [pin-project](https://crates.io/crates/pin-project/1.2.0) 1.2.0 | MIT | the pin-project authors |
| [pin-project-internal](https://crates.io/crates/pin-project-internal/1.2.0) 1.2.0 | MIT | the pin-project-internal authors |
| [pin-project-lite](https://crates.io/crates/pin-project-lite/0.2.19) 0.2.19 | MIT | the pin-project-lite authors |
| [pin-utils](https://crates.io/crates/pin-utils/0.1.1) 0.1.1 | MIT | Copyright 2018 The pin-utils authors; Copyright (c) 2018 The pin-utils authors |
| [pkcs8](https://crates.io/crates/pkcs8/0.10.2) 0.10.2 | MIT | Copyright (c) 2020-2023 The RustCrypto Project Developers |
| [pnet_base](https://crates.io/crates/pnet_base/0.34.0) 0.34.0 | MIT | Copyright (c) 2014-2016 Robert Clipsham |
| [pnet_macros](https://crates.io/crates/pnet_macros/0.34.0) 0.34.0 | MIT | Copyright (c) 2014-2016 Robert Clipsham |
| [pnet_macros_support](https://crates.io/crates/pnet_macros_support/0.34.0) 0.34.0 | MIT | Copyright (c) 2014-2016 Robert Clipsham |
| [poly1305](https://crates.io/crates/poly1305/0.8.0) 0.8.0 | MIT | Copyright (c) 2015-2019 RustCrypto Developers |
| [polyval](https://crates.io/crates/polyval/0.6.2) 0.6.2 | MIT | Copyright (c) 2019-2023 RustCrypto Developers |
| [portable-atomic](https://crates.io/crates/portable-atomic/1.15.0) 1.15.0 | MIT | the portable-atomic authors |
| [portable-atomic-util](https://crates.io/crates/portable-atomic-util/0.2.8) 0.2.8 | MIT | the portable-atomic-util authors |
| [potential_utf](https://crates.io/crates/potential_utf/0.1.6) 0.1.6 | Unicode-3.0 | Copyright © 2020-2024 Unicode, Inc. |
| [powerfmt](https://crates.io/crates/powerfmt/0.2.1) 0.2.1 | MIT | Copyright 2023 Jacob Pratt et al.; Copyright (c) 2023 Jacob Pratt et al. |
| [ppv-lite86](https://crates.io/crates/ppv-lite86/0.2.21) 0.2.21 | MIT | Copyright 2019 The CryptoCorrosion Contributors; Copyright (c) 2019 The CryptoCorrosion Contributors |
| [primal-check](https://crates.io/crates/primal-check/0.3.4) 0.3.4 | MIT | Copyright (c) 2014 Huon Wilson |
| [primeorder](https://crates.io/crates/primeorder/0.13.6) 0.13.6 | MIT | Copyright (c) 2020-2023 RustCrypto Developers |
| [proc-macro2](https://crates.io/crates/proc-macro2/1.0.112) 1.0.112 | MIT | by David Tolnay, Alex Crichton |
| [quinn](https://crates.io/crates/quinn/0.11.12) 0.11.12 | MIT | Copyright (c) 2018 The quinn Developers |
| [quinn-proto](https://crates.io/crates/quinn-proto/0.11.19) 0.11.19 | MIT | Copyright (c) 2018 The quinn Developers |
| [quinn-udp](https://crates.io/crates/quinn-udp/0.5.16) 0.5.16 | MIT | Copyright (c) 2018 The quinn Developers |
| [quote](https://crates.io/crates/quote/1.0.47) 1.0.47 | MIT | by David Tolnay |
| [rand](https://crates.io/crates/rand/0.10.5) 0.10.5 | MIT | Copyright 2018 Developers of the Rand project; Copyright (c) 2014 The Rust Project Developers |
| [rand](https://crates.io/crates/rand/0.8.8) 0.8.8 | MIT | Copyright 2018 Developers of the Rand project; Copyright (c) 2014 The Rust Project Developers |
| [rand](https://crates.io/crates/rand/0.9.5) 0.9.5 | MIT | Copyright 2018 Developers of the Rand project; Copyright (c) 2014 The Rust Project Developers |
| [rand_chacha](https://crates.io/crates/rand_chacha/0.10.1) 0.10.1 | MIT | Copyright 2018 Developers of the Rand project; Copyright (c) 2014 The Rust Project Developers |
| [rand_chacha](https://crates.io/crates/rand_chacha/0.3.1) 0.3.1 | MIT | Copyright 2018 Developers of the Rand project; Copyright (c) 2014 The Rust Project Developers |
| [rand_chacha](https://crates.io/crates/rand_chacha/0.9.0) 0.9.0 | MIT | Copyright 2018 Developers of the Rand project; Copyright (c) 2014 The Rust Project Developers |
| [rand_core](https://crates.io/crates/rand_core/0.10.1) 0.10.1 | MIT | Copyright (c) 2018-2026 The Rand Project Developers |
| [rand_core](https://crates.io/crates/rand_core/0.6.4) 0.6.4 | MIT | Copyright 2018 Developers of the Rand project; Copyright (c) 2014 The Rust Project Developers |
| [rand_core](https://crates.io/crates/rand_core/0.9.5) 0.9.5 | MIT | Copyright 2018 Developers of the Rand project; Copyright (c) 2014 The Rust Project Developers |
| [rand_pcg](https://crates.io/crates/rand_pcg/0.10.3) 0.10.3 | MIT | Copyright (c) 2014-2017 Melissa O'Neill and PCG Project contributors; Copyright 2018 Developers of the Rand project |
| [rayon](https://crates.io/crates/rayon/1.12.0) 1.12.0 | MIT | Copyright (c) 2010 The Rust Project Developers |
| [rayon-core](https://crates.io/crates/rayon-core/1.13.0) 1.13.0 | MIT | Copyright (c) 2010 The Rust Project Developers |
| [realfft](https://crates.io/crates/realfft/3.5.1) 3.5.1 | MIT | Copyright (c) 2020 Henrik Enquist and RealFFT contributors |
| [regex](https://crates.io/crates/regex/1.13.2) 1.13.2 | MIT | Copyright (c) 2014 The Rust Project Developers |
| [regex-automata](https://crates.io/crates/regex-automata/0.4.19) 0.4.19 | MIT | Copyright (c) 2014 The Rust Project Developers |
| [regex-syntax](https://crates.io/crates/regex-syntax/0.8.12) 0.8.12 | MIT | Copyright (c) 2014 The Rust Project Developers |
| [reqwest](https://crates.io/crates/reqwest/0.12.28) 0.12.28 | MIT | Copyright 2016 Sean McArthur; Copyright (c) 2016-2025 Sean McArthur |
| [rfc6979](https://crates.io/crates/rfc6979/0.4.0) 0.4.0 | MIT | Copyright 2018-2022 RustCrypto Developers; Copyright (c) 2018-2022 RustCrypto Developers |
| [ring](https://crates.io/crates/ring/0.17.14) 0.17.14 | Apache-2.0 AND ISC | Copyright (c) 2009 The Go Authors. All rights reserved.; Copyright 2015 The Chromium Authors. All rights reserved.; Copyright 2015-2025 Brian Smith. |
| [ringbuf](https://crates.io/crates/ringbuf/0.4.8) 0.4.8 | MIT | Copyright (c) 2019 Alexey Gerasev |
| [rubato](https://crates.io/crates/rubato/0.16.2) 0.16.2 | MIT | Copyright (c) 2020 Henrik Enquist |
| [rustc-hash](https://crates.io/crates/rustc-hash/2.1.5) 2.1.5 | MIT | by The Rust Project Developers |
| [rustfft](https://crates.io/crates/rustfft/6.4.1) 6.4.1 | MIT | Copyright (c) 2015 The RustFFT Developers |
| [rustls](https://crates.io/crates/rustls/0.22.4) 0.22.4 | MIT | Copyright (c) 2016, Joseph Birr-Pixton <jpixton@gmail.com>; Copyright (c) 2016 Joseph Birr-Pixton <jpixton@gmail.com> |
| [rustls](https://crates.io/crates/rustls/0.23.49) 0.23.49 | MIT | Copyright (c) 2016, Joseph Birr-Pixton <jpixton@gmail.com>; Copyright (c) 2016 Joseph Birr-Pixton <jpixton@gmail.com> |
| [rustls-native-certs](https://crates.io/crates/rustls-native-certs/0.8.5) 0.8.5 | MIT | Copyright (c) 2016, Joseph Birr-Pixton <jpixton@gmail.com>; Copyright (c) 2016 Joseph Birr-Pixton <jpixton@gmail.com> |
| [rustls-pki-types](https://crates.io/crates/rustls-pki-types/1.16.0) 1.16.0 | MIT | Copyright 2023 Dirkjan Ochtman; Copyright (c) 2023 Dirkjan Ochtman <dirkjan@ochtman.nl> |
| [rustls-webpki](https://crates.io/crates/rustls-webpki/0.102.8) 0.102.8 | ISC | Copyright 2015 Brian Smith. |
| [rustls-webpki](https://crates.io/crates/rustls-webpki/0.103.17) 0.103.17 | ISC | Copyright 2015 Brian Smith. |
| [rusty_pool](https://crates.io/crates/rusty_pool/0.7.0) 0.7.0 | Apache-2.0 | by robinfriedli |
| [ryu](https://crates.io/crates/ryu/1.0.23) 1.0.23 | Apache-2.0 | by David Tolnay |
| [salsa20](https://crates.io/crates/salsa20/0.10.2) 0.10.2 | MIT | Copyright (c) 2019 Eric McCorkle |
| [schannel](https://crates.io/crates/schannel/0.1.31) 0.1.31 | MIT | Copyright (c) 2015 steffengy |
| [scopeguard](https://crates.io/crates/scopeguard/1.2.0) 1.2.0 | MIT | Copyright (c) 2016-2019 Ulrik Sverdrup "bluss" and scopeguard developers |
| [scrypt](https://crates.io/crates/scrypt/0.11.0) 0.11.0 | MIT | Copyright (c) 2021-2023 The RustCrypto Project Developers |
| [sec1](https://crates.io/crates/sec1/0.7.3) 0.7.3 | MIT | Copyright (c) 2021-2022 The RustCrypto Project Developers |
| [secrecy](https://crates.io/crates/secrecy/0.8.0) 0.8.0 | MIT | Copyright (c) 2019 iqlusion |
| [serde](https://crates.io/crates/serde/1.0.230) 1.0.230 | MIT | by Erick Tryzelaar, David Tolnay |
| [serde-aux](https://crates.io/crates/serde-aux/4.7.0) 4.7.0 | MIT | Copyright (c) 2018 Victor Polevoy |
| [serde-value](https://crates.io/crates/serde-value/0.7.0) 0.7.0 | MIT | Copyright (c) 2016 arcnmx |
| [serde_bytes](https://crates.io/crates/serde_bytes/0.11.19) 0.11.19 | MIT | by David Tolnay |
| [serde_core](https://crates.io/crates/serde_core/1.0.230) 1.0.230 | MIT | by Erick Tryzelaar, David Tolnay |
| [serde_cow](https://crates.io/crates/serde_cow/0.1.2) 0.1.2 | MIT | Copyright (c) 2024 GnomedDev |
| [serde_derive](https://crates.io/crates/serde_derive/1.0.230) 1.0.230 | MIT | by Erick Tryzelaar, David Tolnay |
| [serde_json](https://crates.io/crates/serde_json/1.0.157) 1.0.157 | MIT | the serde_json authors |
| [serde_repr](https://crates.io/crates/serde_repr/0.1.21) 0.1.21 | MIT | by David Tolnay |
| [serde_urlencoded](https://crates.io/crates/serde_urlencoded/0.7.1) 0.7.1 | MIT | Copyright (c) 2016 Anthony Ramine |
| [serenity](https://crates.io/crates/serenity/0.12.5) 0.12.5 | ISC | Copyright (c) 2016, Serenity Contributors |
| [serenity-voice-model](https://crates.io/crates/serenity-voice-model/0.3.0) 0.3.0 | ISC | by Alex M. M. |
| [sha1](https://crates.io/crates/sha1/0.10.7) 0.10.7 | MIT | Copyright (c) 2006-2009 Graydon Hoare; Copyright (c) 2009-2013 Mozilla Foundation; Copyright (c) 2016 Artyom Pavlov |
| [sha1_smol](https://crates.io/crates/sha1_smol/1.0.1) 1.0.1 | BSD-3-Clause | Copyright (c) 2018, the respective contributors, as shown by the AUTHORS file.; Copyright (c) 2006-2009 Graydon Hoare; Copyright (c) 2009-2013 Mozilla Foundation |
| [sha2](https://crates.io/crates/sha2/0.10.9) 0.10.9 | MIT | Copyright (c) 2006-2009 Graydon Hoare; Copyright (c) 2009-2013 Mozilla Foundation; Copyright (c) 2016 Artyom Pavlov |
| [shorthand](https://crates.io/crates/shorthand/0.1.1) 0.1.1 | MIT | Copyright 2020 Luro02; Copyright (c) 2020 Lucas |
| [signature](https://crates.io/crates/signature/2.2.0) 2.2.0 | MIT | Copyright (c) 2018-2023 RustCrypto Developers |
| [simd-adler32](https://crates.io/crates/simd-adler32/0.3.10) 0.3.10 | MIT | Copyright (c) [2021] [Marvin Countryman] |
| [simdutf8](https://crates.io/crates/simdutf8/0.1.5) 0.1.5 | MIT | by Hans Kratz |
| [slab](https://crates.io/crates/slab/0.4.12) 0.4.12 | MIT | Copyright (c) 2019 Carl Lerche |
| [smallvec](https://crates.io/crates/smallvec/1.16.7) 1.16.7 | MIT | Copyright (c) 2018 The Servo Project Developers |
| [socket2](https://crates.io/crates/socket2/0.5.10) 0.5.10 | MIT | Copyright (c) 2014 Alex Crichton |
| [socket2](https://crates.io/crates/socket2/0.6.7) 0.6.7 | MIT | Copyright (c) 2014 Alex Crichton |
| [songbird](https://crates.io/crates/songbird/0.6.1) 0.6.1 | ISC | by Kyle Simpson |
| [spin](https://crates.io/crates/spin/0.9.9) 0.9.9 | MIT | Copyright (c) 2014 Mathijs van de Nes |
| [spki](https://crates.io/crates/spki/0.7.3) 0.7.3 | MIT | Copyright (c) 2021-2023 The RustCrypto Project Developers |
| [stable-vec](https://crates.io/crates/stable-vec/0.4.3) 0.4.3 | MIT | Copyright (c) 2016 stable-vec Developers |
| [stable_deref_trait](https://crates.io/crates/stable_deref_trait/1.2.1) 1.2.1 | MIT | Copyright (c) 2017 Robert Grosse |
| [stream_lib](https://crates.io/crates/stream_lib/0.5.2) 0.5.2 | ISC | by Valdemar Erk |
| [streamcatcher](https://crates.io/crates/streamcatcher/1.0.1) 1.0.1 | MIT | by Kyle Simpson |
| [strength_reduce](https://crates.io/crates/strength_reduce/0.2.4) 0.2.4 | MIT | Copyright (c) 2015 The RustFFT Developers |
| [strsim](https://crates.io/crates/strsim/0.9.3) 0.9.3 | MIT | Copyright (c) 2015 Danny Guo; Copyright (c) 2016 Titus Wormer <tituswormer@gmail.com> |
| [strum](https://crates.io/crates/strum/0.17.1) 0.17.1 | MIT | Copyright (c) 2019 Peter Glotfelty |
| [strum_macros](https://crates.io/crates/strum_macros/0.17.1) 0.17.1 | MIT | Copyright (c) 2019 Peter Glotfelty |
| [subtle](https://crates.io/crates/subtle/2.6.1) 2.6.1 | BSD-3-Clause | Copyright (c) 2016-2017 Isis Agora Lovecruft, Henry de Valence. All rights reserved.; Copyright (c) 2016-2024 Isis Agora Lovecruft. All rights reserved. |
| [symphonia](https://crates.io/crates/symphonia/0.5.5) 0.5.5 | MPL-2.0 | by Philip Deljanov |
| [symphonia-core](https://crates.io/crates/symphonia-core/0.5.5) 0.5.5 | MPL-2.0 | by Philip Deljanov |
| [symphonia-metadata](https://crates.io/crates/symphonia-metadata/0.5.5) 0.5.5 | MPL-2.0 | by Philip Deljanov |
| [syn](https://crates.io/crates/syn/1.0.109) 1.0.109 | MIT | by David Tolnay |
| [syn](https://crates.io/crates/syn/2.0.119) 2.0.119 | MIT | by David Tolnay |
| [syn](https://crates.io/crates/syn/3.0.10) 3.0.10 | MIT | by David Tolnay |
| [sync_wrapper](https://crates.io/crates/sync_wrapper/1.0.3) 1.0.3 | Apache-2.0 | by Actyx AG |
| [synstructure](https://crates.io/crates/synstructure/0.14.0) 0.14.0 | MIT | Copyright 2016 Nika Layzell |
| [thiserror](https://crates.io/crates/thiserror/1.0.69) 1.0.69 | MIT | by David Tolnay |
| [thiserror](https://crates.io/crates/thiserror/2.0.24) 2.0.24 | MIT | by David Tolnay |
| [thiserror-impl](https://crates.io/crates/thiserror-impl/1.0.69) 1.0.69 | MIT | by David Tolnay |
| [thiserror-impl](https://crates.io/crates/thiserror-impl/2.0.24) 2.0.24 | MIT | by David Tolnay |
| [time](https://crates.io/crates/time/0.3.55) 0.3.55 | MIT | Copyright (c) Jacob Pratt et al. |
| [time-core](https://crates.io/crates/time-core/0.1.9) 0.1.9 | MIT | Copyright (c) Jacob Pratt et al. |
| [time-macros](https://crates.io/crates/time-macros/0.2.32) 0.2.32 | MIT | Copyright (c) Jacob Pratt et al. |
| [tinystr](https://crates.io/crates/tinystr/0.8.5) 0.8.5 | Unicode-3.0 | Copyright © 2020-2024 Unicode, Inc. |
| [tinyvec](https://crates.io/crates/tinyvec/1.13.3) 1.13.3 | MIT | Copyright (c) 2019 Daniel "Lokathor" Gee. |
| [tls_codec](https://crates.io/crates/tls_codec/0.4.2) 0.4.2 | MIT | Copyright (c) 2020 The RustCrypto Project Developers |
| [tls_codec_derive](https://crates.io/crates/tls_codec_derive/0.4.2) 0.4.2 | MIT | Copyright (c) 2020 The RustCrypto Project Developers |
| [tokio](https://crates.io/crates/tokio/1.55.0) 1.55.0 | MIT | Copyright (c) Tokio Contributors |
| [tokio-macros](https://crates.io/crates/tokio-macros/2.7.2) 2.7.2 | MIT | Copyright (c) 2019 Yoshua Wuyts; Copyright (c) Tokio Contributors |
| [tokio-rustls](https://crates.io/crates/tokio-rustls/0.25.0) 0.25.0 | MIT | Copyright 2017 quininer kel; Copyright (c) 2017 quininer kel |
| [tokio-rustls](https://crates.io/crates/tokio-rustls/0.26.6) 0.26.6 | MIT | Copyright 2017 quininer kel; Copyright (c) 2017 quininer kel |
| [tokio-tungstenite](https://crates.io/crates/tokio-tungstenite/0.21.0) 0.21.0 | MIT | Copyright (c) 2017 Daniel Abramov; Copyright (c) 2017 Alexey Galakhov |
| [tokio-tungstenite](https://crates.io/crates/tokio-tungstenite/0.26.2) 0.26.2 | MIT | Copyright (c) 2017 Daniel Abramov; Copyright (c) 2017 Alexey Galakhov |
| [tokio-util](https://crates.io/crates/tokio-util/0.7.20) 0.7.20 | MIT | Copyright (c) Tokio Contributors |
| [tokio-websockets](https://crates.io/crates/tokio-websockets/0.11.4) 0.11.4 | MIT | Copyright (c) 2021 Jens Reidel |
| [tokio-websockets](https://crates.io/crates/tokio-websockets/0.13.4) 0.13.4 | MIT | Copyright (c) 2021 Jens Reidel |
| [tower](https://crates.io/crates/tower/0.5.3) 0.5.3 | MIT | Copyright (c) 2019 Tower Contributors |
| [tower-http](https://crates.io/crates/tower-http/0.6.11) 0.6.11 | MIT | Copyright (c) 2019-2021 Tower Contributors |
| [tower-layer](https://crates.io/crates/tower-layer/0.3.3) 0.3.3 | MIT | Copyright (c) 2019 Tower Contributors |
| [tower-service](https://crates.io/crates/tower-service/0.3.3) 0.3.3 | MIT | Copyright (c) 2019 Tower Contributors |
| [tracing](https://crates.io/crates/tracing/0.1.45) 0.1.45 | MIT | Copyright (c) 2019 Tokio Contributors |
| [tracing-attributes](https://crates.io/crates/tracing-attributes/0.1.32) 0.1.32 | MIT | Copyright (c) 2019 Tokio Contributors |
| [tracing-core](https://crates.io/crates/tracing-core/0.1.37) 0.1.37 | MIT | Copyright (c) 2019 Tokio Contributors |
| [tracing-futures](https://crates.io/crates/tracing-futures/0.2.5) 0.2.5 | MIT | Copyright (c) 2019 Tokio Contributors |
| [transpose](https://crates.io/crates/transpose/0.2.3) 0.2.3 | MIT | Copyright 2022 The transpose developers; Copyright (c) 2022 The transpose Developers |
| [try-lock](https://crates.io/crates/try-lock/0.2.5) 0.2.5 | MIT | Copyright (c) 2018-2023 Sean McArthur; Copyright (c) 2016 Alex Crichton |
| [tungstenite](https://crates.io/crates/tungstenite/0.21.0) 0.21.0 | MIT | Copyright (c) 2017 Alexey Galakhov; Copyright (c) 2016 Jason Housley |
| [tungstenite](https://crates.io/crates/tungstenite/0.26.2) 0.26.2 | MIT | Copyright (c) 2017 Alexey Galakhov; Copyright (c) 2016 Jason Housley |
| [twilight-gateway](https://crates.io/crates/twilight-gateway/0.17.1) 0.17.1 | ISC | by Twilight Contributors |
| [twilight-gateway-queue](https://crates.io/crates/twilight-gateway-queue/0.17.0) 0.17.0 | ISC | by Twilight Contributors |
| [twilight-model](https://crates.io/crates/twilight-model/0.17.1) 0.17.1 | ISC | by Twilight Contributors |
| [typemap_rev](https://crates.io/crates/typemap_rev/0.3.0) 0.3.0 | ISC | Copyright (c) 2016, Alex M. M. <acdenissk69@gmail.com> |
| [typenum](https://crates.io/crates/typenum/1.20.1) 1.20.1 | MIT | Copyright 2014 Paho Lurie-Gregg; Copyright (c) 2014 Paho Lurie-Gregg |
| [unicase](https://crates.io/crates/unicase/2.10.0) 2.10.0 | MIT | Copyright (c) 2014-2026 Sean McArthur |
| [unicode-ident](https://crates.io/crates/unicode-ident/1.0.27) 1.0.27 | (MIT OR Apache-2.0) AND Unicode-3.0 | Copyright © 1991-2023 Unicode, Inc. |
| [unicode-segmentation](https://crates.io/crates/unicode-segmentation/1.14.0) 1.14.0 | MIT | Copyright (c) 2015 The Rust Project Developers |
| [universal-hash](https://crates.io/crates/universal-hash/0.5.1) 0.5.1 | MIT | Copyright (c) 2019-2020 RustCrypto Developers |
| [untrusted](https://crates.io/crates/untrusted/0.9.0) 0.9.0 | ISC | Copyright 2015-2016 Brian Smith. |
| [url](https://crates.io/crates/url/2.5.9) 2.5.9 | MIT | Copyright (c) 2013-2025 The rust-url developers |
| [utf-8](https://crates.io/crates/utf-8/0.7.6) 0.7.6 | MIT | by Simon Sapin |
| [utf8_iter](https://crates.io/crates/utf8_iter/1.1.0) 1.1.0 | MIT | by Henri Sivonen |
| [utf_types](https://crates.io/crates/utf_types/1.0.0) 1.0.0 | MIT | by Henri Sivonen |
| [uuid](https://crates.io/crates/uuid/1.30.0) 1.30.0 | MIT | Copyright (c) 2014 The Rust Project Developers; Copyright (c) 2018 Ashley Mannix, Christopher Armstrong, Dylan DPC, Hunar Roop Kahlon |
| [want](https://crates.io/crates/want/0.3.2) 0.3.2 | MIT | Copyright (c) 2018-2019 Sean McArthur |
| [webpki-roots](https://crates.io/crates/webpki-roots/0.26.11) 0.26.11 | CDLA-Permissive-2.0 | the webpki-roots authors |
| [webpki-roots](https://crates.io/crates/webpki-roots/1.0.12) 1.0.12 | CDLA-Permissive-2.0 | the webpki-roots authors |
| [winapi](https://crates.io/crates/winapi/0.3.9) 0.3.9 | MIT | Copyright (c) 2015-2018 The winapi-rs Developers |
| [winapi-x86_64-pc-windows-gnu](https://crates.io/crates/winapi-x86_64-pc-windows-gnu/0.4.0) 0.4.0 | MIT | by Peter Atashian |
| [windows-link](https://crates.io/crates/windows-link/0.101.0) 0.101.0 | MIT | Copyright (c) Microsoft Corporation. |
| [windows-link](https://crates.io/crates/windows-link/0.2.1) 0.2.1 | MIT | Copyright (c) Microsoft Corporation. |
| [windows-sys](https://crates.io/crates/windows-sys/0.52.0) 0.52.0 | MIT | Copyright (c) Microsoft Corporation. |
| [windows-sys](https://crates.io/crates/windows-sys/0.61.2) 0.61.2 | MIT | Copyright (c) Microsoft Corporation. |
| [windows-targets](https://crates.io/crates/windows-targets/0.52.6) 0.52.6 | MIT | Copyright (c) Microsoft Corporation. |
| [windows_x86_64_gnu](https://crates.io/crates/windows_x86_64_gnu/0.52.6) 0.52.6 | MIT | Copyright (c) Microsoft Corporation. |
| [writeable](https://crates.io/crates/writeable/0.6.4) 0.6.4 | Unicode-3.0 | Copyright © 2020-2024 Unicode, Inc. |
| [x25519-dalek](https://crates.io/crates/x25519-dalek/2.0.1) 2.0.1 | BSD-3-Clause | Copyright (c) 2017-2021 isis agora lovecruft. All rights reserved.; Copyright (c) 2019-2021 DebugSteven. All rights reserved. |
| [yoke](https://crates.io/crates/yoke/0.8.4) 0.8.4 | Unicode-3.0 | Copyright © 2020-2024 Unicode, Inc. |
| [yoke-derive](https://crates.io/crates/yoke-derive/0.8.4) 0.8.4 | Unicode-3.0 | Copyright © 2020-2024 Unicode, Inc. |
| [zerocopy](https://crates.io/crates/zerocopy/0.8.66) 0.8.66 | MIT | Copyright 2023 The Fuchsia Authors; Copyright 2019 The Fuchsia Authors. |
| [zerofrom](https://crates.io/crates/zerofrom/0.1.8) 0.1.8 | Unicode-3.0 | Copyright © 2020-2024 Unicode, Inc. |
| [zerofrom-derive](https://crates.io/crates/zerofrom-derive/0.1.8) 0.1.8 | Unicode-3.0 | Copyright © 2020-2024 Unicode, Inc. |
| [zeroize](https://crates.io/crates/zeroize/1.9.2) 1.9.2 | MIT | Copyright (c) 2018-2026 The RustCrypto Project Developers |
| [zeroize_derive](https://crates.io/crates/zeroize_derive/1.5.0) 1.5.0 | MIT | Copyright (c) 2019-2026 The RustCrypto Project Developers |
| [zerotrie](https://crates.io/crates/zerotrie/0.2.5) 0.2.5 | Unicode-3.0 | Copyright © 2020-2024 Unicode, Inc. |
| [zerovec](https://crates.io/crates/zerovec/0.11.9) 0.11.9 | Unicode-3.0 | Copyright © 2020-2024 Unicode, Inc. |
| [zerovec-derive](https://crates.io/crates/zerovec-derive/0.11.7) 0.11.7 | Unicode-3.0 | Copyright © 2020-2024 Unicode, Inc. |
| [zlib-rs](https://crates.io/crates/zlib-rs/0.6.10) 0.6.10 | Zlib | the zlib-rs authors |
| [zmij](https://crates.io/crates/zmij/1.0.23) 1.0.23 | MIT | by David Tolnay |

## MIT License

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.


## ISC License

```
ISC License:

Copyright (c) 2004-2010 by Internet Systems Consortium, Inc. ("ISC")
Copyright (c) 1995-2003 by Internet Software Consortium

Permission to use, copy, modify, and/or distribute this software for any purpose with or without fee is hereby granted, provided that the above copyright notice and this permission notice appear in all copies.

THE SOFTWARE IS PROVIDED "AS IS" AND ISC DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL ISC BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
```

## Apache License 2.0

```
Apache License
Version 2.0, January 2004
http://www.apache.org/licenses/

TERMS AND CONDITIONS FOR USE, REPRODUCTION, AND DISTRIBUTION

1. Definitions.

"License" shall mean the terms and conditions for use, reproduction, and distribution as defined by Sections 1 through 9 of this document.

"Licensor" shall mean the copyright owner or entity authorized by the copyright owner that is granting the License.

"Legal Entity" shall mean the union of the acting entity and all other entities that control, are controlled by, or are under common control with that entity. For the purposes of this definition, "control" means (i) the power, direct or indirect, to cause the direction or management of such entity, whether by contract or otherwise, or (ii) ownership of fifty percent (50%) or more of the outstanding shares, or (iii) beneficial ownership of such entity.

"You" (or "Your") shall mean an individual or Legal Entity exercising permissions granted by this License.

"Source" form shall mean the preferred form for making modifications, including but not limited to software source code, documentation source, and configuration files.

"Object" form shall mean any form resulting from mechanical transformation or translation of a Source form, including but not limited to compiled object code, generated documentation, and conversions to other media types.

"Work" shall mean the work of authorship, whether in Source or Object form, made available under the License, as indicated by a copyright notice that is included in or attached to the work (an example is provided in the Appendix below).

"Derivative Works" shall mean any work, whether in Source or Object form, that is based on (or derived from) the Work and for which the editorial revisions, annotations, elaborations, or other modifications represent, as a whole, an original work of authorship. For the purposes of this License, Derivative Works shall not include works that remain separable from, or merely link (or bind by name) to the interfaces of, the Work and Derivative Works thereof.

"Contribution" shall mean any work of authorship, including the original version of the Work and any modifications or additions to that Work or Derivative Works thereof, that is intentionally submitted to Licensor for inclusion in the Work by the copyright owner or by an individual or Legal Entity authorized to submit on behalf of the copyright owner. For the purposes of this definition, "submitted" means any form of electronic, verbal, or written communication sent to the Licensor or its representatives, including but not limited to communication on electronic mailing lists, source code control systems, and issue tracking systems that are managed by, or on behalf of, the Licensor for the purpose of discussing and improving the Work, but excluding communication that is conspicuously marked or otherwise designated in writing by the copyright owner as "Not a Contribution."

"Contributor" shall mean Licensor and any individual or Legal Entity on behalf of whom a Contribution has been received by Licensor and subsequently incorporated within the Work.

2. Grant of Copyright License. Subject to the terms and conditions of this License, each Contributor hereby grants to You a perpetual, worldwide, non-exclusive, no-charge, royalty-free, irrevocable copyright license to reproduce, prepare Derivative Works of, publicly display, publicly perform, sublicense, and distribute the Work and such Derivative Works in Source or Object form.

3. Grant of Patent License. Subject to the terms and conditions of this License, each Contributor hereby grants to You a perpetual, worldwide, non-exclusive, no-charge, royalty-free, irrevocable (except as stated in this section) patent license to make, have made, use, offer to sell, sell, import, and otherwise transfer the Work, where such license applies only to those patent claims licensable by such Contributor that are necessarily infringed by their Contribution(s) alone or by combination of their Contribution(s) with the Work to which such Contribution(s) was submitted. If You institute patent litigation against any entity (including a cross-claim or counterclaim in a lawsuit) alleging that the Work or a Contribution incorporated within the Work constitutes direct or contributory patent infringement, then any patent licenses granted to You under this License for that Work shall terminate as of the date such litigation is filed.

4. Redistribution. You may reproduce and distribute copies of the Work or Derivative Works thereof in any medium, with or without modifications, and in Source or Object form, provided that You meet the following conditions:

     (a) You must give any other recipients of the Work or Derivative Works a copy of this License; and

     (b) You must cause any modified files to carry prominent notices stating that You changed the files; and

     (c) You must retain, in the Source form of any Derivative Works that You distribute, all copyright, patent, trademark, and attribution notices from the Source form of the Work, excluding those notices that do not pertain to any part of the Derivative Works; and

     (d) If the Work includes a "NOTICE" text file as part of its distribution, then any Derivative Works that You distribute must include a readable copy of the attribution notices contained within such NOTICE file, excluding those notices that do not pertain to any part of the Derivative Works, in at least one of the following places: within a NOTICE text file distributed as part of the Derivative Works; within the Source form or documentation, if provided along with the Derivative Works; or, within a display generated by the Derivative Works, if and wherever such third-party notices normally appear. The contents of the NOTICE file are for informational purposes only and do not modify the License. You may add Your own attribution notices within Derivative Works that You distribute, alongside or as an addendum to the NOTICE text from the Work, provided that such additional attribution notices cannot be construed as modifying the License.

     You may add Your own copyright statement to Your modifications and may provide additional or different license terms and conditions for use, reproduction, or distribution of Your modifications, or for any such Derivative Works as a whole, provided Your use, reproduction, and distribution of the Work otherwise complies with the conditions stated in this License.

5. Submission of Contributions. Unless You explicitly state otherwise, any Contribution intentionally submitted for inclusion in the Work by You to the Licensor shall be under the terms and conditions of this License, without any additional terms or conditions. Notwithstanding the above, nothing herein shall supersede or modify the terms of any separate license agreement you may have executed with Licensor regarding such Contributions.

6. Trademarks. This License does not grant permission to use the trade names, trademarks, service marks, or product names of the Licensor, except as required for reasonable and customary use in describing the origin of the Work and reproducing the content of the NOTICE file.

7. Disclaimer of Warranty. Unless required by applicable law or agreed to in writing, Licensor provides the Work (and each Contributor provides its Contributions) on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied, including, without limitation, any warranties or conditions of TITLE, NON-INFRINGEMENT, MERCHANTABILITY, or FITNESS FOR A PARTICULAR PURPOSE. You are solely responsible for determining the appropriateness of using or redistributing the Work and assume any risks associated with Your exercise of permissions under this License.

8. Limitation of Liability. In no event and under no legal theory, whether in tort (including negligence), contract, or otherwise, unless required by applicable law (such as deliberate and grossly negligent acts) or agreed to in writing, shall any Contributor be liable to You for damages, including any direct, indirect, special, incidental, or consequential damages of any character arising as a result of this License or out of the use or inability to use the Work (including but not limited to damages for loss of goodwill, work stoppage, computer failure or malfunction, or any and all other commercial damages or losses), even if such Contributor has been advised of the possibility of such damages.

9. Accepting Warranty or Additional Liability. While redistributing the Work or Derivative Works thereof, You may choose to offer, and charge a fee for, acceptance of support, warranty, indemnity, or other liability obligations and/or rights consistent with this License. However, in accepting such obligations, You may act only on Your own behalf and on Your sole responsibility, not on behalf of any other Contributor, and only if You agree to indemnify, defend, and hold each Contributor harmless for any liability incurred by, or claims asserted against, such Contributor by reason of your accepting any such warranty or additional liability.

END OF TERMS AND CONDITIONS

APPENDIX: How to apply the Apache License to your work.

To apply the Apache License to your work, attach the following boilerplate notice, with the fields enclosed by brackets "[]" replaced with your own identifying information. (Don't include the brackets!)  The text should be enclosed in the appropriate comment syntax for the file format. We also recommend that a file or class name and description of purpose be included on the same "printed page" as the copyright notice for easier identification within third-party archives.

Copyright [yyyy] [name of copyright owner]

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
```

## Mozilla Public License 2.0

```
Mozilla Public License Version 2.0
==================================

1. Definitions
--------------

1.1. "Contributor"
    means each individual or legal entity that creates, contributes to
    the creation of, or owns Covered Software.

1.2. "Contributor Version"
    means the combination of the Contributions of others (if any) used
    by a Contributor and that particular Contributor's Contribution.

1.3. "Contribution"
    means Covered Software of a particular Contributor.

1.4. "Covered Software"
    means Source Code Form to which the initial Contributor has attached
    the notice in Exhibit A, the Executable Form of such Source Code
    Form, and Modifications of such Source Code Form, in each case
    including portions thereof.

1.5. "Incompatible With Secondary Licenses"
    means

    (a) that the initial Contributor has attached the notice described
        in Exhibit B to the Covered Software; or

    (b) that the Covered Software was made available under the terms of
        version 1.1 or earlier of the License, but not also under the
        terms of a Secondary License.

1.6. "Executable Form"
    means any form of the work other than Source Code Form.

1.7. "Larger Work"
    means a work that combines Covered Software with other material, in 
    a separate file or files, that is not Covered Software.

1.8. "License"
    means this document.

1.9. "Licensable"
    means having the right to grant, to the maximum extent possible,
    whether at the time of the initial grant or subsequently, any and
    all of the rights conveyed by this License.

1.10. "Modifications"
    means any of the following:

    (a) any file in Source Code Form that results from an addition to,
        deletion from, or modification of the contents of Covered
        Software; or

    (b) any new file in Source Code Form that contains any Covered
        Software.

1.11. "Patent Claims" of a Contributor
    means any patent claim(s), including without limitation, method,
    process, and apparatus claims, in any patent Licensable by such
    Contributor that would be infringed, but for the grant of the
    License, by the making, using, selling, offering for sale, having
    made, import, or transfer of either its Contributions or its
    Contributor Version.

1.12. "Secondary License"
    means either the GNU General Public License, Version 2.0, the GNU
    Lesser General Public License, Version 2.1, the GNU Affero General
    Public License, Version 3.0, or any later versions of those
    licenses.

1.13. "Source Code Form"
    means the form of the work preferred for making modifications.

1.14. "You" (or "Your")
    means an individual or a legal entity exercising rights under this
    License. For legal entities, "You" includes any entity that
    controls, is controlled by, or is under common control with You. For
    purposes of this definition, "control" means (a) the power, direct
    or indirect, to cause the direction or management of such entity,
    whether by contract or otherwise, or (b) ownership of more than
    fifty percent (50%) of the outstanding shares or beneficial
    ownership of such entity.

2. License Grants and Conditions
--------------------------------

2.1. Grants

Each Contributor hereby grants You a world-wide, royalty-free,
non-exclusive license:

(a) under intellectual property rights (other than patent or trademark)
    Licensable by such Contributor to use, reproduce, make available,
    modify, display, perform, distribute, and otherwise exploit its
    Contributions, either on an unmodified basis, with Modifications, or
    as part of a Larger Work; and

(b) under Patent Claims of such Contributor to make, use, sell, offer
    for sale, have made, import, and otherwise transfer either its
    Contributions or its Contributor Version.

2.2. Effective Date

The licenses granted in Section 2.1 with respect to any Contribution
become effective for each Contribution on the date the Contributor first
distributes such Contribution.

2.3. Limitations on Grant Scope

The licenses granted in this Section 2 are the only rights granted under
this License. No additional rights or licenses will be implied from the
distribution or licensing of Covered Software under this License.
Notwithstanding Section 2.1(b) above, no patent license is granted by a
Contributor:

(a) for any code that a Contributor has removed from Covered Software;
    or

(b) for infringements caused by: (i) Your and any other third party's
    modifications of Covered Software, or (ii) the combination of its
    Contributions with other software (except as part of its Contributor
    Version); or

(c) under Patent Claims infringed by Covered Software in the absence of
    its Contributions.

This License does not grant any rights in the trademarks, service marks,
or logos of any Contributor (except as may be necessary to comply with
the notice requirements in Section 3.4).

2.4. Subsequent Licenses

No Contributor makes additional grants as a result of Your choice to
distribute the Covered Software under a subsequent version of this
License (see Section 10.2) or under the terms of a Secondary License (if
permitted under the terms of Section 3.3).

2.5. Representation

Each Contributor represents that the Contributor believes its
Contributions are its original creation(s) or it has sufficient rights
to grant the rights to its Contributions conveyed by this License.

2.6. Fair Use

This License is not intended to limit any rights You have under
applicable copyright doctrines of fair use, fair dealing, or other
equivalents.

2.7. Conditions

Sections 3.1, 3.2, 3.3, and 3.4 are conditions of the licenses granted
in Section 2.1.

3. Responsibilities
-------------------

3.1. Distribution of Source Form

All distribution of Covered Software in Source Code Form, including any
Modifications that You create or to which You contribute, must be under
the terms of this License. You must inform recipients that the Source
Code Form of the Covered Software is governed by the terms of this
License, and how they can obtain a copy of this License. You may not
attempt to alter or restrict the recipients' rights in the Source Code
Form.

3.2. Distribution of Executable Form

If You distribute Covered Software in Executable Form then:

(a) such Covered Software must also be made available in Source Code
    Form, as described in Section 3.1, and You must inform recipients of
    the Executable Form how they can obtain a copy of such Source Code
    Form by reasonable means in a timely manner, at a charge no more
    than the cost of distribution to the recipient; and

(b) You may distribute such Executable Form under the terms of this
    License, or sublicense it under different terms, provided that the
    license for the Executable Form does not attempt to limit or alter
    the recipients' rights in the Source Code Form under this License.

3.3. Distribution of a Larger Work

You may create and distribute a Larger Work under terms of Your choice,
provided that You also comply with the requirements of this License for
the Covered Software. If the Larger Work is a combination of Covered
Software with a work governed by one or more Secondary Licenses, and the
Covered Software is not Incompatible With Secondary Licenses, this
License permits You to additionally distribute such Covered Software
under the terms of such Secondary License(s), so that the recipient of
the Larger Work may, at their option, further distribute the Covered
Software under the terms of either this License or such Secondary
License(s).

3.4. Notices

You may not remove or alter the substance of any license notices
(including copyright notices, patent notices, disclaimers of warranty,
or limitations of liability) contained within the Source Code Form of
the Covered Software, except that You may alter any license notices to
the extent required to remedy known factual inaccuracies.

3.5. Application of Additional Terms

You may choose to offer, and to charge a fee for, warranty, support,
indemnity or liability obligations to one or more recipients of Covered
Software. However, You may do so only on Your own behalf, and not on
behalf of any Contributor. You must make it absolutely clear that any
such warranty, support, indemnity, or liability obligation is offered by
You alone, and You hereby agree to indemnify every Contributor for any
liability incurred by such Contributor as a result of warranty, support,
indemnity or liability terms You offer. You may include additional
disclaimers of warranty and limitations of liability specific to any
jurisdiction.

4. Inability to Comply Due to Statute or Regulation
---------------------------------------------------

If it is impossible for You to comply with any of the terms of this
License with respect to some or all of the Covered Software due to
statute, judicial order, or regulation then You must: (a) comply with
the terms of this License to the maximum extent possible; and (b)
describe the limitations and the code they affect. Such description must
be placed in a text file included with all distributions of the Covered
Software under this License. Except to the extent prohibited by statute
or regulation, such description must be sufficiently detailed for a
recipient of ordinary skill to be able to understand it.

5. Termination
--------------

5.1. The rights granted under this License will terminate automatically
if You fail to comply with any of its terms. However, if You become
compliant, then the rights granted under this License from a particular
Contributor are reinstated (a) provisionally, unless and until such
Contributor explicitly and finally terminates Your grants, and (b) on an
ongoing basis, if such Contributor fails to notify You of the
non-compliance by some reasonable means prior to 60 days after You have
come back into compliance. Moreover, Your grants from a particular
Contributor are reinstated on an ongoing basis if such Contributor
notifies You of the non-compliance by some reasonable means, this is the
first time You have received notice of non-compliance with this License
from such Contributor, and You become compliant prior to 30 days after
Your receipt of the notice.

5.2. If You initiate litigation against any entity by asserting a patent
infringement claim (excluding declaratory judgment actions,
counter-claims, and cross-claims) alleging that a Contributor Version
directly or indirectly infringes any patent, then the rights granted to
You by any and all Contributors for the Covered Software under Section
2.1 of this License shall terminate.

5.3. In the event of termination under Sections 5.1 or 5.2 above, all
end user license agreements (excluding distributors and resellers) which
have been validly granted by You or Your distributors under this License
prior to termination shall survive termination.

************************************************************************
*                                                                      *
*  6. Disclaimer of Warranty                                           *
*  -------------------------                                           *
*                                                                      *
*  Covered Software is provided under this License on an "as is"       *
*  basis, without warranty of any kind, either expressed, implied, or  *
*  statutory, including, without limitation, warranties that the       *
*  Covered Software is free of defects, merchantable, fit for a        *
*  particular purpose or non-infringing. The entire risk as to the     *
*  quality and performance of the Covered Software is with You.        *
*  Should any Covered Software prove defective in any respect, You     *
*  (not any Contributor) assume the cost of any necessary servicing,   *
*  repair, or correction. This disclaimer of warranty constitutes an   *
*  essential part of this License. No use of any Covered Software is   *
*  authorized under this License except under this disclaimer.         *
*                                                                      *
************************************************************************

************************************************************************
*                                                                      *
*  7. Limitation of Liability                                          *
*  --------------------------                                          *
*                                                                      *
*  Under no circumstances and under no legal theory, whether tort      *
*  (including negligence), contract, or otherwise, shall any           *
*  Contributor, or anyone who distributes Covered Software as          *
*  permitted above, be liable to You for any direct, indirect,         *
*  special, incidental, or consequential damages of any character      *
*  including, without limitation, damages for lost profits, loss of    *
*  goodwill, work stoppage, computer failure or malfunction, or any    *
*  and all other commercial damages or losses, even if such party      *
*  shall have been informed of the possibility of such damages. This   *
*  limitation of liability shall not apply to liability for death or   *
*  personal injury resulting from such party's negligence to the       *
*  extent applicable law prohibits such limitation. Some               *
*  jurisdictions do not allow the exclusion or limitation of           *
*  incidental or consequential damages, so this exclusion and          *
*  limitation may not apply to You.                                    *
*                                                                      *
************************************************************************

8. Litigation
-------------

Any litigation relating to this License may be brought only in the
courts of a jurisdiction where the defendant maintains its principal
place of business and such litigation shall be governed by laws of that
jurisdiction, without reference to its conflict-of-law provisions.
Nothing in this Section shall prevent a party's ability to bring
cross-claims or counter-claims.

9. Miscellaneous
----------------

This License represents the complete agreement concerning the subject
matter hereof. If any provision of this License is held to be
unenforceable, such provision shall be reformed only to the extent
necessary to make it enforceable. Any law or regulation which provides
that the language of a contract shall be construed against the drafter
shall not be used to construe this License against a Contributor.

10. Versions of the License
---------------------------

10.1. New Versions

Mozilla Foundation is the license steward. Except as provided in Section
10.3, no one other than the license steward has the right to modify or
publish new versions of this License. Each version will be given a
distinguishing version number.

10.2. Effect of New Versions

You may distribute the Covered Software under the terms of the version
of the License under which You originally received the Covered Software,
or under the terms of any subsequent version published by the license
steward.

10.3. Modified Versions

If you create software not governed by this License, and you want to
create a new license for such software, you may create and use a
modified version of this License if you rename the license and remove
any references to the name of the license steward (except to note that
such modified license differs from this License).

10.4. Distributing Source Code Form that is Incompatible With Secondary
Licenses

If You choose to distribute Source Code Form that is Incompatible With
Secondary Licenses under the terms of this version of the License, the
notice described in Exhibit B of this License must be attached.

Exhibit A - Source Code Form License Notice
-------------------------------------------

  This Source Code Form is subject to the terms of the Mozilla Public
  License, v. 2.0. If a copy of the MPL was not distributed with this
  file, You can obtain one at https://mozilla.org/MPL/2.0/.

If it is not possible or desirable to put the notice in a particular
file, then You may include the notice in a location (such as a LICENSE
file in a relevant directory) where a recipient would be likely to look
for such a notice.

You may add additional accurate notices of copyright ownership.

Exhibit B - "Incompatible With Secondary Licenses" Notice
---------------------------------------------------------

  This Source Code Form is "Incompatible With Secondary Licenses", as
  defined by the Mozilla Public License, v. 2.0.
```

## Other license texts

**Opus**

```
Copyright 2001-2023 Xiph.Org, Skype Limited, Octasic,
                    Jean-Marc Valin, Timothy B. Terriberry,
                    CSIRO, Gregory Maxwell, Mark Borgerding,
                    Erik de Castro Lopo, Mozilla, Amazon

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions
are met:

- Redistributions of source code must retain the above copyright
notice, this list of conditions and the following disclaimer.

- Redistributions in binary form must reproduce the above copyright
notice, this list of conditions and the following disclaimer in the
documentation and/or other materials provided with the distribution.

- Neither the name of Internet Society, IETF or IETF Trust, nor the
names of specific contributors, may be used to endorse or promote
products derived from this software without specific prior written
permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
``AS IS'' AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER
OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

Opus is subject to the royalty-free patent licenses which are
specified at:

Xiph.Org Foundation:
https://datatracker.ietf.org/ipr/1524/

Microsoft Corporation:
https://datatracker.ietf.org/ipr/1914/

Broadcom Corporation:
https://datatracker.ietf.org/ipr/1526/
```

**curve25519-dalek**

```
Copyright (c) 2016-2021 isis agora lovecruft. All rights reserved.
Copyright (c) 2016-2021 Henry de Valence. All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are
met:

1. Redistributions of source code must retain the above copyright
notice, this list of conditions and the following disclaimer.

2. Redistributions in binary form must reproduce the above copyright
notice, this list of conditions and the following disclaimer in the
documentation and/or other materials provided with the distribution.

3. Neither the name of the copyright holder nor the names of its
contributors may be used to endorse or promote products derived from
this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS
IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED
TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A
PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED
TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE. 

========================================================================

Portions of curve25519-dalek were originally derived from Adam Langley's
Go ed25519 implementation, found at <https://github.com/agl/ed25519/>,
under the following licence:

========================================================================

Copyright (c) 2012 The Go Authors. All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are
met:

   * Redistributions of source code must retain the above copyright
notice, this list of conditions and the following disclaimer.
   * Redistributions in binary form must reproduce the above
copyright notice, this list of conditions and the following disclaimer
in the documentation and/or other materials provided with the
distribution.
   * Neither the name of Google Inc. nor the names of its
contributors may be used to endorse or promote products derived from
this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS
IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED
TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A
PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER
OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

**ed25519-dalek, subtle, x25519-dalek**

```
Copyright (c) 2017-2019 isis agora lovecruft. All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are
met:

1. Redistributions of source code must retain the above copyright
notice, this list of conditions and the following disclaimer.

2. Redistributions in binary form must reproduce the above copyright
notice, this list of conditions and the following disclaimer in the
documentation and/or other materials provided with the distribution.

3. Neither the name of the copyright holder nor the names of its
contributors may be used to endorse or promote products derived from
this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS
IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED
TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A
PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED
TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

**encoding_rs**

```
encoding_rs is copyright Mozilla Foundation.

Licensed under the Apache License, Version 2.0
<LICENSE-APACHE or
https://www.apache.org/licenses/LICENSE-2.0> or the MIT
license <LICENSE-MIT or https://opensource.org/licenses/MIT>,
at your option. All files in the project carrying such
notice may not be copied, modified, or distributed except
according to those terms.

This crate includes data derived from the data files supplied
with the WHATWG Encoding Standard, which, when incorporated into
source code, are licensed under the BSD 3-Clause License
<LICENSE-WHATWG>.

Test code within encoding_rs is dedicated to the Public Domain when so
designated (see the individual files for PD/CC0-dedicated sections).
```

**encoding_rs**

```
Apache License
                           Version 2.0, January 2004
                        http://www.apache.org/licenses/

   TERMS AND CONDITIONS FOR USE, REPRODUCTION, AND DISTRIBUTION

   1. Definitions.

      "License" shall mean the terms and conditions for use, reproduction,
      and distribution as defined by Sections 1 through 9 of this document.

      "Licensor" shall mean the copyright owner or entity authorized by
      the copyright owner that is granting the License.

      "Legal Entity" shall mean the union of the acting entity and all
      other entities that control, are controlled by, or are under common
      control with that entity. For the purposes of this definition,
      "control" means (i) the power, direct or indirect, to cause the
      direction or management of such entity, whether by contract or
      otherwise, or (ii) ownership of fifty percent (50%) or more of the
      outstanding shares, or (iii) beneficial ownership of such entity.

      "You" (or "Your") shall mean an individual or Legal Entity
      exercising permissions granted by this License.

      "Source" form shall mean the preferred form for making modifications,
      including but not limited to software source code, documentation
      source, and configuration files.

      "Object" form shall mean any form resulting from mechanical
      transformation or translation of a Source form, including but
      not limited to compiled object code, generated documentation,
      and conversions to other media types.

      "Work" shall mean the work of authorship, whether in Source or
      Object form, made available under the License, as indicated by a
      copyright notice that is included in or attached to the work
      (an example is provided in the Appendix below).

      "Derivative Works" shall mean any work, whether in Source or Object
      form, that is based on (or derived from) the Work and for which the
      editorial revisions, annotations, elaborations, or other modifications
      represent, as a whole, an original work of authorship. For the purposes
      of this License, Derivative Works shall not include works that remain
      separable from, or merely link (or bind by name) to the interfaces of,
      the Work and Derivative Works thereof.

      "Contribution" shall mean any work of authorship, including
      the original version of the Work and any modifications or additions
      to that Work or Derivative Works thereof, that is intentionally
      submitted to Licensor for inclusion in the Work by the copyright owner
      or by an individual or Legal Entity authorized to submit on behalf of
      the copyright owner. For the purposes of this definition, "submitted"
      means any form of electronic, verbal, or written communication sent
      to the Licensor or its representatives, including but not limited to
      communication on electronic mailing lists, source code control systems,
      and issue tracking systems that are managed by, or on behalf of, the
      Licensor for the purpose of discussing and improving the Work, but
      excluding communication that is conspicuously marked or otherwise
      designated in writing by the copyright owner as "Not a Contribution."

      "Contributor" shall mean Licensor and any individual or Legal Entity
      on behalf of whom a Contribution has been received by Licensor and
      subsequently incorporated within the Work.

   2. Grant of Copyright License. Subject to the terms and conditions of
      this License, each Contributor hereby grants to You a perpetual,
      worldwide, non-exclusive, no-charge, royalty-free, irrevocable
      copyright license to reproduce, prepare Derivative Works of,
      publicly display, publicly perform, sublicense, and distribute the
      Work and such Derivative Works in Source or Object form.

   3. Grant of Patent License. Subject to the terms and conditions of
      this License, each Contributor hereby grants to You a perpetual,
      worldwide, non-exclusive, no-charge, royalty-free, irrevocable
      (except as stated in this section) patent license to make, have made,
      use, offer to sell, sell, import, and otherwise transfer the Work,
      where such license applies only to those patent claims licensable
      by such Contributor that are necessarily infringed by their
      Contribution(s) alone or by combination of their Contribution(s)
      with the Work to which such Contribution(s) was submitted. If You
      institute patent litigation against any entity (including a
      cross-claim or counterclaim in a lawsuit) alleging that the Work
      or a Contribution incorporated within the Work constitutes direct
      or contributory patent infringement, then any patent licenses
      granted to You under this License for that Work shall terminate
      as of the date such litigation is filed.

   4. Redistribution. You may reproduce and distribute copies of the
      Work or Derivative Works thereof in any medium, with or without
      modifications, and in Source or Object form, provided that You
      meet the following conditions:

      (a) You must give any other recipients of the Work or
          Derivative Works a copy of this License; and

      (b) You must cause any modified files to carry prominent notices
          stating that You changed the files; and

      (c) You must retain, in the Source form of any Derivative Works
          that You distribute, all copyright, patent, trademark, and
          attribution notices from the Source form of the Work,
          excluding those notices that do not pertain to any part of
          the Derivative Works; and

      (d) If the Work includes a "NOTICE" text file as part of its
          distribution, then any Derivative Works that You distribute must
          include a readable copy of the attribution notices contained
          within such NOTICE file, excluding those notices that do not
          pertain to any part of the Derivative Works, in at least one
          of the following places: within a NOTICE text file distributed
          as part of the Derivative Works; within the Source form or
          documentation, if provided along with the Derivative Works; or,
          within a display generated by the Derivative Works, if and
          wherever such third-party notices normally appear. The contents
          of the NOTICE file are for informational purposes only and
          do not modify the License. You may add Your own attribution
          notices within Derivative Works that You distribute, alongside
          or as an addendum to the NOTICE text from the Work, provided
          that such additional attribution notices cannot be construed
          as modifying the License.

      You may add Your own copyright statement to Your modifications and
      may provide additional or different license terms and conditions
      for use, reproduction, or distribution of Your modifications, or
      for any such Derivative Works as a whole, provided Your use,
      reproduction, and distribution of the Work otherwise complies with
      the conditions stated in this License.

   5. Submission of Contributions. Unless You explicitly state otherwise,
      any Contribution intentionally submitted for inclusion in the Work
      by You to the Licensor shall be under the terms and conditions of
      this License, without any additional terms or conditions.
      Notwithstanding the above, nothing herein shall supersede or modify
      the terms of any separate license agreement you may have executed
      with Licensor regarding such Contributions.

   6. Trademarks. This License does not grant permission to use the trade
      names, trademarks, service marks, or product names of the Licensor,
      except as required for reasonable and customary use in describing the
      origin of the Work and reproducing the content of the NOTICE file.

   7. Disclaimer of Warranty. Unless required by applicable law or
      agreed to in writing, Licensor provides the Work (and each
      Contributor provides its Contributions) on an "AS IS" BASIS,
      WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or
      implied, including, without limitation, any warranties or conditions
      of TITLE, NON-INFRINGEMENT, MERCHANTABILITY, or FITNESS FOR A
      PARTICULAR PURPOSE. You are solely responsible for determining the
      appropriateness of using or redistributing the Work and assume any
      risks associated with Your exercise of permissions under this License.

   8. Limitation of Liability. In no event and under no legal theory,
      whether in tort (including negligence), contract, or otherwise,
      unless required by applicable law (such as deliberate and grossly
      negligent acts) or agreed to in writing, shall any Contributor be
      liable to You for damages, including any direct, indirect, special,
      incidental, or consequential damages of any character arising as a
      result of this License or out of the use or inability to use the
      Work (including but not limited to damages for loss of goodwill,
      work stoppage, computer failure or malfunction, or any and all
      other commercial damages or losses), even if such Contributor
      has been advised of the possibility of such damages.

   9. Accepting Warranty or Additional Liability. While redistributing
      the Work or Derivative Works thereof, You may choose to offer,
      and charge a fee for, acceptance of support, warranty, indemnity,
      or other liability obligations and/or rights consistent with this
      License. However, in accepting such obligations, You may act only
      on Your own behalf and on Your sole responsibility, not on behalf
      of any other Contributor, and only if You agree to indemnify,
      defend, and hold each Contributor harmless for any liability
      incurred by, or claims asserted against, such Contributor by reason
      of your accepting any such warranty or additional liability.

   END OF TERMS AND CONDITIONS

   APPENDIX: How to apply the Apache License to your work.

      To apply the Apache License to your work, attach the following
      boilerplate notice, with the fields enclosed by brackets "[]"
      replaced with your own identifying information. (Don't include
      the brackets!)  The text should be enclosed in the appropriate
      comment syntax for the file format. We also recommend that a
      file or class name and description of purpose be included on the
      same "printed page" as the copyright notice for easier
      identification within third-party archives.

   Copyright [yyyy] [name of copyright owner]

   Licensed under the Apache License, Version 2.0 (the "License");
   you may not use this file except in compliance with the License.
   You may obtain a copy of the License at

       http://www.apache.org/licenses/LICENSE-2.0

   Unless required by applicable law or agreed to in writing, software
   distributed under the License is distributed on an "AS IS" BASIS,
   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
   See the License for the specific language governing permissions and
   limitations under the License.
```

**encoding_rs, unicode-ident**

```
Copyright Mozilla Foundation

Permission is hereby granted, free of charge, to any
person obtaining a copy of this software and associated
documentation files (the "Software"), to deal in the
Software without restriction, including without
limitation the rights to use, copy, modify, merge,
publish, distribute, sublicense, and/or sell copies of
the Software, and to permit persons to whom the Software
is furnished to do so, subject to the following
conditions:

The above copyright notice and this permission notice
shall be included in all copies or substantial portions
of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF
ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED
TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A
PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT
SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION
OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR
IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
DEALINGS IN THE SOFTWARE.
```

**encoding_rs**

```
Copyright © WHATWG (Apple, Google, Mozilla, Microsoft).

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

1. Redistributions of source code must retain the above copyright notice, this
   list of conditions and the following disclaimer.

2. Redistributions in binary form must reproduce the above copyright notice,
   this list of conditions and the following disclaimer in the documentation
   and/or other materials provided with the distribution.

3. Neither the name of the copyright holder nor the names of its
   contributors may be used to endorse or promote products derived from
   this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

**icu_collections, icu_locale_core, icu_normalizer, icu_normalizer_data, icu_properties, icu_properties_data, icu_provider, litemap, potential_utf, tinystr, writeable, yoke, yoke-derive, zerofrom, zerofrom-derive, zerotrie, zerovec, zerovec-derive**

```
UNICODE LICENSE V3

COPYRIGHT AND PERMISSION NOTICE

Copyright © 2020-2024 Unicode, Inc.

NOTICE TO USER: Carefully read the following legal agreement. BY
DOWNLOADING, INSTALLING, COPYING OR OTHERWISE USING DATA FILES, AND/OR
SOFTWARE, YOU UNEQUIVOCALLY ACCEPT, AND AGREE TO BE BOUND BY, ALL OF THE
TERMS AND CONDITIONS OF THIS AGREEMENT. IF YOU DO NOT AGREE, DO NOT
DOWNLOAD, INSTALL, COPY, DISTRIBUTE OR USE THE DATA FILES OR SOFTWARE.

Permission is hereby granted, free of charge, to any person obtaining a
copy of data files and any associated documentation (the "Data Files") or
software and any associated documentation (the "Software") to deal in the
Data Files or Software without restriction, including without limitation
the rights to use, copy, modify, merge, publish, distribute, and/or sell
copies of the Data Files or Software, and to permit persons to whom the
Data Files or Software are furnished to do so, provided that either (a)
this copyright and permission notice appear with all copies of the Data
Files or Software, or (b) this copyright and permission notice appear in
associated Documentation.

THE DATA FILES AND SOFTWARE ARE PROVIDED "AS IS", WITHOUT WARRANTY OF ANY
KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT OF
THIRD PARTY RIGHTS.

IN NO EVENT SHALL THE COPYRIGHT HOLDER OR HOLDERS INCLUDED IN THIS NOTICE
BE LIABLE FOR ANY CLAIM, OR ANY SPECIAL INDIRECT OR CONSEQUENTIAL DAMAGES,
OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION,
ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THE DATA
FILES OR SOFTWARE.

Except as contained in this notice, the name of a copyright holder shall
not be used in advertising or otherwise to promote the sale, use or other
dealings in these Data Files or Software without prior written
authorization of the copyright holder.

SPDX-License-Identifier: Unicode-3.0

—

Portions of ICU4X may have been adapted from ICU4C and/or ICU4J.
ICU 1.8.1 to ICU 57.1 © 1995-2016 International Business Machines Corporation and others.
```

**instant**

```
Copyright (c) 2019, Sébastien Crozet
All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

1. Redistributions of source code must retain the above copyright notice, this
   list of conditions and the following disclaimer.

2. Redistributions in binary form must reproduce the above copyright notice,
   this list of conditions and the following disclaimer in the documentation
   and/or other materials provided with the distribution.

3. Neither the name of the author nor the names of its contributors may be used
   to endorse or promote products derived from this software without specific
   prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

**nanorand**

```
The zlib/libpng License
=======================

Copyright (c) 2021 lucy

This software is provided 'as-is', without any express or implied warranty. In
no event will the authors be held liable for any damages arising from the use of
this software.

Permission is granted to anyone to use this software for any purpose, including
commercial applications, and to alter it and redistribute it freely, subject to
the following restrictions:

1.  The origin of this software must not be misrepresented; you must not claim
    that you wrote the original software. If you use this software in a product,
    an acknowledgment in the product documentation would be appreciated but is
    not required.

2.  Altered source versions must be plainly marked as such, and must not be
    misrepresented as being the original software.

3.  This notice may not be removed or altered from any source distribution.
```

**ring**

```
*ring* uses an "ISC" license, like BoringSSL used to use, for new code
files. See LICENSE-other-bits for the text of that license.

See LICENSE-BoringSSL for code that was sourced from BoringSSL under the
Apache 2.0 license. Some code that was sourced from BoringSSL under the ISC
license. In each case, the license info is at the top of the file.

See src/polyfill/once_cell/LICENSE-APACHE and src/polyfill/once_cell/LICENSE-MIT
for the license to code that was sourced from the once_cell project.
```

**ring**

```
Apache License
                           Version 2.0, January 2004
                        http://www.apache.org/licenses/

   TERMS AND CONDITIONS FOR USE, REPRODUCTION, AND DISTRIBUTION

   1. Definitions.

      "License" shall mean the terms and conditions for use, reproduction,
      and distribution as defined by Sections 1 through 9 of this document.

      "Licensor" shall mean the copyright owner or entity authorized by
      the copyright owner that is granting the License.

      "Legal Entity" shall mean the union of the acting entity and all
      other entities that control, are controlled by, or are under common
      control with that entity. For the purposes of this definition,
      "control" means (i) the power, direct or indirect, to cause the
      direction or management of such entity, whether by contract or
      otherwise, or (ii) ownership of fifty percent (50%) or more of the
      outstanding shares, or (iii) beneficial ownership of such entity.

      "You" (or "Your") shall mean an individual or Legal Entity
      exercising permissions granted by this License.

      "Source" form shall mean the preferred form for making modifications,
      including but not limited to software source code, documentation
      source, and configuration files.

      "Object" form shall mean any form resulting from mechanical
      transformation or translation of a Source form, including but
      not limited to compiled object code, generated documentation,
      and conversions to other media types.

      "Work" shall mean the work of authorship, whether in Source or
      Object form, made available under the License, as indicated by a
      copyright notice that is included in or attached to the work
      (an example is provided in the Appendix below).

      "Derivative Works" shall mean any work, whether in Source or Object
      form, that is based on (or derived from) the Work and for which the
      editorial revisions, annotations, elaborations, or other modifications
      represent, as a whole, an original work of authorship. For the purposes
      of this License, Derivative Works shall not include works that remain
      separable from, or merely link (or bind by name) to the interfaces of,
      the Work and Derivative Works thereof.

      "Contribution" shall mean any work of authorship, including
      the original version of the Work and any modifications or additions
      to that Work or Derivative Works thereof, that is intentionally
      submitted to Licensor for inclusion in the Work by the copyright owner
      or by an individual or Legal Entity authorized to submit on behalf of
      the copyright owner. For the purposes of this definition, "submitted"
      means any form of electronic, verbal, or written communication sent
      to the Licensor or its representatives, including but not limited to
      communication on electronic mailing lists, source code control systems,
      and issue tracking systems that are managed by, or on behalf of, the
      Licensor for the purpose of discussing and improving the Work, but
      excluding communication that is conspicuously marked or otherwise
      designated in writing by the copyright owner as "Not a Contribution."

      "Contributor" shall mean Licensor and any individual or Legal Entity
      on behalf of whom a Contribution has been received by Licensor and
      subsequently incorporated within the Work.

   2. Grant of Copyright License. Subject to the terms and conditions of
      this License, each Contributor hereby grants to You a perpetual,
      worldwide, non-exclusive, no-charge, royalty-free, irrevocable
      copyright license to reproduce, prepare Derivative Works of,
      publicly display, publicly perform, sublicense, and distribute the
      Work and such Derivative Works in Source or Object form.

   3. Grant of Patent License. Subject to the terms and conditions of
      this License, each Contributor hereby grants to You a perpetual,
      worldwide, non-exclusive, no-charge, royalty-free, irrevocable
      (except as stated in this section) patent license to make, have made,
      use, offer to sell, sell, import, and otherwise transfer the Work,
      where such license applies only to those patent claims licensable
      by such Contributor that are necessarily infringed by their
      Contribution(s) alone or by combination of their Contribution(s)
      with the Work to which such Contribution(s) was submitted. If You
      institute patent litigation against any entity (including a
      cross-claim or counterclaim in a lawsuit) alleging that the Work
      or a Contribution incorporated within the Work constitutes direct
      or contributory patent infringement, then any patent licenses
      granted to You under this License for that Work shall terminate
      as of the date such litigation is filed.

   4. Redistribution. You may reproduce and distribute copies of the
      Work or Derivative Works thereof in any medium, with or without
      modifications, and in Source or Object form, provided that You
      meet the following conditions:

      (a) You must give any other recipients of the Work or
          Derivative Works a copy of this License; and

      (b) You must cause any modified files to carry prominent notices
          stating that You changed the files; and

      (c) You must retain, in the Source form of any Derivative Works
          that You distribute, all copyright, patent, trademark, and
          attribution notices from the Source form of the Work,
          excluding those notices that do not pertain to any part of
          the Derivative Works; and

      (d) If the Work includes a "NOTICE" text file as part of its
          distribution, then any Derivative Works that You distribute must
          include a readable copy of the attribution notices contained
          within such NOTICE file, excluding those notices that do not
          pertain to any part of the Derivative Works, in at least one
          of the following places: within a NOTICE text file distributed
          as part of the Derivative Works; within the Source form or
          documentation, if provided along with the Derivative Works; or,
          within a display generated by the Derivative Works, if and
          wherever such third-party notices normally appear. The contents
          of the NOTICE file are for informational purposes only and
          do not modify the License. You may add Your own attribution
          notices within Derivative Works that You distribute, alongside
          or as an addendum to the NOTICE text from the Work, provided
          that such additional attribution notices cannot be construed
          as modifying the License.

      You may add Your own copyright statement to Your modifications and
      may provide additional or different license terms and conditions
      for use, reproduction, or distribution of Your modifications, or
      for any such Derivative Works as a whole, provided Your use,
      reproduction, and distribution of the Work otherwise complies with
      the conditions stated in this License.

   5. Submission of Contributions. Unless You explicitly state otherwise,
      any Contribution intentionally submitted for inclusion in the Work
      by You to the Licensor shall be under the terms and conditions of
      this License, without any additional terms or conditions.
      Notwithstanding the above, nothing herein shall supersede or modify
      the terms of any separate license agreement you may have executed
      with Licensor regarding such Contributions.

   6. Trademarks. This License does not grant permission to use the trade
      names, trademarks, service marks, or product names of the Licensor,
      except as required for reasonable and customary use in describing the
      origin of the Work and reproducing the content of the NOTICE file.

   7. Disclaimer of Warranty. Unless required by applicable law or
      agreed to in writing, Licensor provides the Work (and each
      Contributor provides its Contributions) on an "AS IS" BASIS,
      WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or
      implied, including, without limitation, any warranties or conditions
      of TITLE, NON-INFRINGEMENT, MERCHANTABILITY, or FITNESS FOR A
      PARTICULAR PURPOSE. You are solely responsible for determining the
      appropriateness of using or redistributing the Work and assume any
      risks associated with Your exercise of permissions under this License.

   8. Limitation of Liability. In no event and under no legal theory,
      whether in tort (including negligence), contract, or otherwise,
      unless required by applicable law (such as deliberate and grossly
      negligent acts) or agreed to in writing, shall any Contributor be
      liable to You for damages, including any direct, indirect, special,
      incidental, or consequential damages of any character arising as a
      result of this License or out of the use or inability to use the
      Work (including but not limited to damages for loss of goodwill,
      work stoppage, computer failure or malfunction, or any and all
      other commercial damages or losses), even if such Contributor
      has been advised of the possibility of such damages.

   9. Accepting Warranty or Additional Liability. While redistributing
      the Work or Derivative Works thereof, You may choose to offer,
      and charge a fee for, acceptance of support, warranty, indemnity,
      or other liability obligations and/or rights consistent with this
      License. However, in accepting such obligations, You may act only
      on Your own behalf and on Your sole responsibility, not on behalf
      of any other Contributor, and only if You agree to indemnify,
      defend, and hold each Contributor harmless for any liability
      incurred by, or claims asserted against, such Contributor by reason
      of your accepting any such warranty or additional liability.

   END OF TERMS AND CONDITIONS

   APPENDIX: How to apply the Apache License to your work.

      To apply the Apache License to your work, attach the following
      boilerplate notice, with the fields enclosed by brackets "[]"
      replaced with your own identifying information. (Don't include
      the brackets!)  The text should be enclosed in the appropriate
      comment syntax for the file format. We also recommend that a
      file or class name and description of purpose be included on the
      same "printed page" as the copyright notice for easier
      identification within third-party archives.

   Copyright [yyyy] [name of copyright owner]

   Licensed under the Apache License, Version 2.0 (the "License");
   you may not use this file except in compliance with the License.
   You may obtain a copy of the License at

       http://www.apache.org/licenses/LICENSE-2.0

   Unless required by applicable law or agreed to in writing, software
   distributed under the License is distributed on an "AS IS" BASIS,
   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
   See the License for the specific language governing permissions and
   limitations under the License.


Licenses for support code
-------------------------

Parts of the TLS test suite are under the Go license. This code is not included
in BoringSSL (i.e. libcrypto and libssl) when compiled, however, so
distributing code linked against BoringSSL does not trigger this license:

Copyright (c) 2009 The Go Authors. All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are
met:

   * Redistributions of source code must retain the above copyright
notice, this list of conditions and the following disclaimer.
   * Redistributions in binary form must reproduce the above
copyright notice, this list of conditions and the following disclaimer
in the documentation and/or other materials provided with the
distribution.
   * Neither the name of Google Inc. nor the names of its
contributors may be used to endorse or promote products derived from
this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
"AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.


BoringSSL uses the Chromium test infrastructure to run a continuous build,
trybots etc. The scripts which manage this, and the script for generating build
metadata, are under the Chromium license. Distributing code linked against
BoringSSL does not trigger this license.

Copyright 2015 The Chromium Authors. All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are
met:

   * Redistributions of source code must retain the above copyright
notice, this list of conditions and the following disclaimer.
   * Redistributions in binary form must reproduce the above
copyright notice, this list of conditions and the following disclaimer
in the documentation and/or other materials provided with the
distribution.
   * Neither the name of Google Inc. nor the names of its
contributors may be used to endorse or promote products derived from
this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
"AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

**ring**

```
Copyright 2015-2025 Brian Smith.

Permission to use, copy, modify, and/or distribute this software for any
purpose with or without fee is hereby granted, provided that the above
copyright notice and this permission notice appear in all copies.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY
SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION
OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN
CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
```

**sha1_smol**

```
BSD 3-Clause License

Copyright (c) 2018, the respective contributors, as shown by the AUTHORS file.
All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

* Redistributions of source code must retain the above copyright notice, this
  list of conditions and the following disclaimer.

* Redistributions in binary form must reproduce the above copyright notice,
  this list of conditions and the following disclaimer in the documentation
  and/or other materials provided with the distribution.

* Neither the name of the copyright holder nor the names of its
  contributors may be used to endorse or promote products derived from
  this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

-----

src/simd.rs is licensed under the MIT license:

Copyright (c) 2006-2009 Graydon Hoare
Copyright (c) 2009-2013 Mozilla Foundation

Permission is hereby granted, free of charge, to any
person obtaining a copy of this software and associated
documentation files (the "Software"), to deal in the
Software without restriction, including without
limitation the rights to use, copy, modify, merge,
publish, distribute, sublicense, and/or sell copies of
the Software, and to permit persons to whom the Software
is furnished to do so, subject to the following
conditions:

The above copyright notice and this permission notice
shall be included in all copies or substantial portions
of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF
ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED
TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A
PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT
SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION
OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR
IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
DEALINGS IN THE SOFTWARE.
```

**unicode-ident**

```
Apache License
                        Version 2.0, January 2004
                     http://www.apache.org/licenses/

TERMS AND CONDITIONS FOR USE, REPRODUCTION, AND DISTRIBUTION

1. Definitions.

   "License" shall mean the terms and conditions for use, reproduction,
   and distribution as defined by Sections 1 through 9 of this document.

   "Licensor" shall mean the copyright owner or entity authorized by
   the copyright owner that is granting the License.

   "Legal Entity" shall mean the union of the acting entity and all
   other entities that control, are controlled by, or are under common
   control with that entity. For the purposes of this definition,
   "control" means (i) the power, direct or indirect, to cause the
   direction or management of such entity, whether by contract or
   otherwise, or (ii) ownership of fifty percent (50%) or more of the
   outstanding shares, or (iii) beneficial ownership of such entity.

   "You" (or "Your") shall mean an individual or Legal Entity
   exercising permissions granted by this License.

   "Source" form shall mean the preferred form for making modifications,
   including but not limited to software source code, documentation
   source, and configuration files.

   "Object" form shall mean any form resulting from mechanical
   transformation or translation of a Source form, including but
   not limited to compiled object code, generated documentation,
   and conversions to other media types.

   "Work" shall mean the work of authorship, whether in Source or
   Object form, made available under the License, as indicated by a
   copyright notice that is included in or attached to the work
   (an example is provided in the Appendix below).

   "Derivative Works" shall mean any work, whether in Source or Object
   form, that is based on (or derived from) the Work and for which the
   editorial revisions, annotations, elaborations, or other modifications
   represent, as a whole, an original work of authorship. For the purposes
   of this License, Derivative Works shall not include works that remain
   separable from, or merely link (or bind by name) to the interfaces of,
   the Work and Derivative Works thereof.

   "Contribution" shall mean any work of authorship, including
   the original version of the Work and any modifications or additions
   to that Work or Derivative Works thereof, that is intentionally
   submitted to Licensor for inclusion in the Work by the copyright owner
   or by an individual or Legal Entity authorized to submit on behalf of
   the copyright owner. For the purposes of this definition, "submitted"
   means any form of electronic, verbal, or written communication sent
   to the Licensor or its representatives, including but not limited to
   communication on electronic mailing lists, source code control systems,
   and issue tracking systems that are managed by, or on behalf of, the
   Licensor for the purpose of discussing and improving the Work, but
   excluding communication that is conspicuously marked or otherwise
   designated in writing by the copyright owner as "Not a Contribution."

   "Contributor" shall mean Licensor and any individual or Legal Entity
   on behalf of whom a Contribution has been received by Licensor and
   subsequently incorporated within the Work.

2. Grant of Copyright License. Subject to the terms and conditions of
   this License, each Contributor hereby grants to You a perpetual,
   worldwide, non-exclusive, no-charge, royalty-free, irrevocable
   copyright license to reproduce, prepare Derivative Works of,
   publicly display, publicly perform, sublicense, and distribute the
   Work and such Derivative Works in Source or Object form.

3. Grant of Patent License. Subject to the terms and conditions of
   this License, each Contributor hereby grants to You a perpetual,
   worldwide, non-exclusive, no-charge, royalty-free, irrevocable
   (except as stated in this section) patent license to make, have made,
   use, offer to sell, sell, import, and otherwise transfer the Work,
   where such license applies only to those patent claims licensable
   by such Contributor that are necessarily infringed by their
   Contribution(s) alone or by combination of their Contribution(s)
   with the Work to which such Contribution(s) was submitted. If You
   institute patent litigation against any entity (including a
   cross-claim or counterclaim in a lawsuit) alleging that the Work
   or a Contribution incorporated within the Work constitutes direct
   or contributory patent infringement, then any patent licenses
   granted to You under this License for that Work shall terminate
   as of the date such litigation is filed.

4. Redistribution. You may reproduce and distribute copies of the
   Work or Derivative Works thereof in any medium, with or without
   modifications, and in Source or Object form, provided that You
   meet the following conditions:

   (a) You must give any other recipients of the Work or
       Derivative Works a copy of this License; and

   (b) You must cause any modified files to carry prominent notices
       stating that You changed the files; and

   (c) You must retain, in the Source form of any Derivative Works
       that You distribute, all copyright, patent, trademark, and
       attribution notices from the Source form of the Work,
       excluding those notices that do not pertain to any part of
       the Derivative Works; and

   (d) If the Work includes a "NOTICE" text file as part of its
       distribution, then any Derivative Works that You distribute must
       include a readable copy of the attribution notices contained
       within such NOTICE file, excluding those notices that do not
       pertain to any part of the Derivative Works, in at least one
       of the following places: within a NOTICE text file distributed
       as part of the Derivative Works; within the Source form or
       documentation, if provided along with the Derivative Works; or,
       within a display generated by the Derivative Works, if and
       wherever such third-party notices normally appear. The contents
       of the NOTICE file are for informational purposes only and
       do not modify the License. You may add Your own attribution
       notices within Derivative Works that You distribute, alongside
       or as an addendum to the NOTICE text from the Work, provided
       that such additional attribution notices cannot be construed
       as modifying the License.

   You may add Your own copyright statement to Your modifications and
   may provide additional or different license terms and conditions
   for use, reproduction, or distribution of Your modifications, or
   for any such Derivative Works as a whole, provided Your use,
   reproduction, and distribution of the Work otherwise complies with
   the conditions stated in this License.

5. Submission of Contributions. Unless You explicitly state otherwise,
   any Contribution intentionally submitted for inclusion in the Work
   by You to the Licensor shall be under the terms and conditions of
   this License, without any additional terms or conditions.
   Notwithstanding the above, nothing herein shall supersede or modify
   the terms of any separate license agreement you may have executed
   with Licensor regarding such Contributions.

6. Trademarks. This License does not grant permission to use the trade
   names, trademarks, service marks, or product names of the Licensor,
   except as required for reasonable and customary use in describing the
   origin of the Work and reproducing the content of the NOTICE file.

7. Disclaimer of Warranty. Unless required by applicable law or
   agreed to in writing, Licensor provides the Work (and each
   Contributor provides its Contributions) on an "AS IS" BASIS,
   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or
   implied, including, without limitation, any warranties or conditions
   of TITLE, NON-INFRINGEMENT, MERCHANTABILITY, or FITNESS FOR A
   PARTICULAR PURPOSE. You are solely responsible for determining the
   appropriateness of using or redistributing the Work and assume any
   risks associated with Your exercise of permissions under this License.

8. Limitation of Liability. In no event and under no legal theory,
   whether in tort (including negligence), contract, or otherwise,
   unless required by applicable law (such as deliberate and grossly
   negligent acts) or agreed to in writing, shall any Contributor be
   liable to You for damages, including any direct, indirect, special,
   incidental, or consequential damages of any character arising as a
   result of this License or out of the use or inability to use the
   Work (including but not limited to damages for loss of goodwill,
   work stoppage, computer failure or malfunction, or any and all
   other commercial damages or losses), even if such Contributor
   has been advised of the possibility of such damages.

9. Accepting Warranty or Additional Liability. While redistributing
   the Work or Derivative Works thereof, You may choose to offer,
   and charge a fee for, acceptance of support, warranty, indemnity,
   or other liability obligations and/or rights consistent with this
   License. However, in accepting such obligations, You may act only
   on Your own behalf and on Your sole responsibility, not on behalf
   of any other Contributor, and only if You agree to indemnify,
   defend, and hold each Contributor harmless for any liability
   incurred by, or claims asserted against, such Contributor by reason
   of your accepting any such warranty or additional liability.

END OF TERMS AND CONDITIONS
```

**unicode-ident**

```
UNICODE LICENSE V3

COPYRIGHT AND PERMISSION NOTICE

Copyright © 1991-2023 Unicode, Inc.

NOTICE TO USER: Carefully read the following legal agreement. BY
DOWNLOADING, INSTALLING, COPYING OR OTHERWISE USING DATA FILES, AND/OR
SOFTWARE, YOU UNEQUIVOCALLY ACCEPT, AND AGREE TO BE BOUND BY, ALL OF THE
TERMS AND CONDITIONS OF THIS AGREEMENT. IF YOU DO NOT AGREE, DO NOT
DOWNLOAD, INSTALL, COPY, DISTRIBUTE OR USE THE DATA FILES OR SOFTWARE.

Permission is hereby granted, free of charge, to any person obtaining a
copy of data files and any associated documentation (the "Data Files") or
software and any associated documentation (the "Software") to deal in the
Data Files or Software without restriction, including without limitation
the rights to use, copy, modify, merge, publish, distribute, and/or sell
copies of the Data Files or Software, and to permit persons to whom the
Data Files or Software are furnished to do so, provided that either (a)
this copyright and permission notice appear with all copies of the Data
Files or Software, or (b) this copyright and permission notice appear in
associated Documentation.

THE DATA FILES AND SOFTWARE ARE PROVIDED "AS IS", WITHOUT WARRANTY OF ANY
KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT OF
THIRD PARTY RIGHTS.

IN NO EVENT SHALL THE COPYRIGHT HOLDER OR HOLDERS INCLUDED IN THIS NOTICE
BE LIABLE FOR ANY CLAIM, OR ANY SPECIAL INDIRECT OR CONSEQUENTIAL DAMAGES,
OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION,
ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THE DATA
FILES OR SOFTWARE.

Except as contained in this notice, the name of a copyright holder shall
not be used in advertising or otherwise to promote the sale, use or other
dealings in these Data Files or Software without prior written
authorization of the copyright holder.
```

**webpki-roots**

```
# Community Data License Agreement - Permissive - Version 2.0

This is the Community Data License Agreement - Permissive, Version
2.0 (the "agreement"). Data Provider(s) and Data Recipient(s) agree
as follows:

## 1. Provision of the Data

1.1. A Data Recipient may use, modify, and share the Data made
available by Data Provider(s) under this agreement if that Data
Recipient follows the terms of this agreement.

1.2. This agreement does not impose any restriction on a Data
Recipient's use, modification, or sharing of any portions of the
Data that are in the public domain or that may be used, modified,
or shared under any other legal exception or limitation.

## 2. Conditions for Sharing Data

2.1. A Data Recipient may share Data, with or without modifications, so
long as the Data Recipient makes available the text of this agreement
with the shared Data.

## 3. No Restrictions on Results

3.1. This agreement does not impose any restriction or obligations
with respect to the use, modification, or sharing of Results.

## 4. No Warranty; Limitation of Liability

4.1. All Data Recipients receive the Data subject to the following
terms:

THE DATA IS PROVIDED ON AN "AS IS" BASIS, WITHOUT REPRESENTATIONS,
WARRANTIES OR CONDITIONS OF ANY KIND, EITHER EXPRESS OR IMPLIED
INCLUDING, WITHOUT LIMITATION, ANY WARRANTIES OR CONDITIONS OF TITLE,
NON-INFRINGEMENT, MERCHANTABILITY OR FITNESS FOR A PARTICULAR PURPOSE.

NO DATA PROVIDER SHALL HAVE ANY LIABILITY FOR ANY DIRECT, INDIRECT,
INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING
WITHOUT LIMITATION LOST PROFITS), HOWEVER CAUSED AND ON ANY THEORY OF
LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE DATA OR RESULTS,
EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGES.

## 5. Definitions

5.1. "Data" means the material received by a Data Recipient under
this agreement.

5.2. "Data Provider" means any person who is the source of Data
provided under this agreement and in reliance on a Data Recipient's
agreement to its terms.

5.3. "Data Recipient" means any person who receives Data directly
or indirectly from a Data Provider and agrees to the terms of this
agreement.

5.4. "Results" means any outcome obtained by computational analysis
of Data, including for example machine learning models and models'
insights.
```

**zlib-rs**

```
(C) 2024 Trifecta Tech Foundation 

This software is provided 'as-is', without any express or implied
warranty. In no event will the authors be held liable for any damages
arising from the use of this software.

Permission is granted to anyone to use this software for any purpose,
including commercial applications, and to alter it and redistribute it
freely, subject to the following restrictions:

1. The origin of this software must not be misrepresented; you must not
   claim that you wrote the original software. If you use this software
   in a product, an acknowledgment in the product documentation would be
   appreciated but is not required.

2. Altered source versions must be plainly marked as such, and must not be
   misrepresented as being the original software.

3. This notice may not be removed or altered from any source distribution.
```

## SIL Open Font License 1.1

```
-----------------------------------------------------------
SIL OPEN FONT LICENSE Version 1.1 - 26 February 2007
-----------------------------------------------------------

PREAMBLE
The goals of the Open Font License (OFL) are to stimulate worldwide
development of collaborative font projects, to support the font creation
efforts of academic and linguistic communities, and to provide a free and
open framework in which fonts may be shared and improved in partnership
with others.

The OFL allows the licensed fonts to be used, studied, modified and
redistributed freely as long as they are not sold by themselves. The
fonts, including any derivative works, can be bundled, embedded, 
redistributed and/or sold with any software provided that any reserved
names are not used by derivative works. The fonts and derivatives,
however, cannot be released under any other type of license. The
requirement for fonts to remain under this license does not apply
to any document created using the fonts or their derivatives.

DEFINITIONS
"Font Software" refers to the set of files released by the Copyright
Holder(s) under this license and clearly marked as such. This may
include source files, build scripts and documentation.

"Reserved Font Name" refers to any names specified as such after the
copyright statement(s).

"Original Version" refers to the collection of Font Software components as
distributed by the Copyright Holder(s).

"Modified Version" refers to any derivative made by adding to, deleting,
or substituting -- in part or in whole -- any of the components of the
Original Version, by changing formats or by porting the Font Software to a
new environment.

"Author" refers to any designer, engineer, programmer, technical
writer or other person who contributed to the Font Software.

PERMISSION & CONDITIONS
Permission is hereby granted, free of charge, to any person obtaining
a copy of the Font Software, to use, study, copy, merge, embed, modify,
redistribute, and sell modified and unmodified copies of the Font
Software, subject to the following conditions:

1) Neither the Font Software nor any of its individual components,
in Original or Modified Versions, may be sold by itself.

2) Original or Modified Versions of the Font Software may be bundled,
redistributed and/or sold with any software, provided that each copy
contains the above copyright notice and this license. These can be
included either as stand-alone text files, human-readable headers or
in the appropriate machine-readable metadata fields within text or
binary files as long as those fields can be easily viewed by the user.

3) No Modified Version of the Font Software may use the Reserved Font
Name(s) unless explicit written permission is granted by the corresponding
Copyright Holder. This restriction only applies to the primary font name as
presented to the users.

4) The name(s) of the Copyright Holder(s) or the Author(s) of the Font
Software shall not be used to promote, endorse or advertise any
Modified Version, except to acknowledge the contribution(s) of the
Copyright Holder(s) and the Author(s) or with their explicit written
permission.

5) The Font Software, modified or unmodified, in part or in whole,
must be distributed entirely under this license, and must not be
distributed under any other license. The requirement for fonts to
remain under this license does not apply to any document created
using the Font Software.

TERMINATION
This license becomes null and void if any of the above conditions are
not met.

DISCLAIMER
THE FONT SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO ANY WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT
OF COPYRIGHT, PATENT, TRADEMARK, OR OTHER RIGHT. IN NO EVENT SHALL THE
COPYRIGHT HOLDER BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
INCLUDING ANY GENERAL, SPECIAL, INDIRECT, INCIDENTAL, OR CONSEQUENTIAL
DAMAGES, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
FROM, OUT OF THE USE OR INABILITY TO USE THE FONT SOFTWARE OR FROM
OTHER DEALINGS IN THE FONT SOFTWARE.
```
