# ua_host64 source

`ua_host64` is not included in this template and is not distributed by this
repository.

| Item | Value |
|---|---|
| Upstream | [wild1walker/portmaster-unity](https://github.com/wild1walker/portmaster-unity) |
| License | **MIT**, Copyright (c) 2026 wild1walker |
| Output | `runtime/host/out/arm64/ua_host` (usually renamed `ua_host64`) |
| Purpose | Loads Unity Android players on ARM64 glibc Linux; provides loader / fake JNI / Android shims |

Build:

```sh
git clone --recurse-submodules https://github.com/wild1walker/portmaster-unity
cd portmaster-unity
runtime/build.sh          # output: runtime/host/out/arm64/ua_host
```

For version details, checksums, and patch notes, see the main repository:
<https://github.com/gagadog/miyoo-flip-ports/blob/main/docs/UA-HOST.en.md>

Do not take `ua_host64` from netdisk dumps, all-in-one packs, or "mod menu"
builds.
