# ua_host64 来源

[中文](UA-HOST.md) | [English](UA-HOST.en.md)

`ua_host64` 不在本模板里，也不由本仓库分发。

| 项目 | 值 |
|---|---|
| 上游 | [wild1walker/portmaster-unity](https://github.com/wild1walker/portmaster-unity) |
| 许可 | **MIT**，Copyright (c) 2026 wild1walker |
| 产物 | `runtime/host/out/arm64/ua_host`（通常改名 `ua_host64`） |
| 作用 | 在 ARM64 glibc Linux 上加载 Unity Android player，提供 loader / fake JNI / Android shims |

构建：

```sh
git clone --recurse-submodules https://github.com/wild1walker/portmaster-unity
cd portmaster-unity
runtime/build.sh          # 产物 runtime/host/out/arm64/ua_host
```

更详细的版本、校验和与补丁说明见主仓库：
<https://github.com/gagadog/miyoo-flip-ports/blob/main/docs/UA-HOST.md>

不要从网盘、整合包或“修改器版”里取 `ua_host64`。

