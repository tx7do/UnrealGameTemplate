# 清单热更与签名校验指南

本模板通过 `UGTUpdateManagerSubsystem` 与 `FGTRegistrySignature` 提供轻量级的远程清单拉取、完整性校验、版本门禁和原子缓存回退能力。

## 配置（`Config/DefaultGame.ini`）

```ini
[/Script/UnrealGameTemplate.GTHotUpdateSettings]
Environment=dev
DevServerUrl=http://127.0.0.1:8080
TestServerUrl=http://127.0.0.1:8080
ProdServerUrl=https://cdn.example.com
ManifestPath=Games/games.json
SignatureSecret=
RequestTimeoutSeconds=10.0
```

- `SignatureSecret` 留空时跳过签名校验；填入密钥后会使用 RFC 2104 HMAC-SHA1（常量时间比较）校验响应头 `X-Manifest-Signature`。

## 本地演练

```powershell
# 1) 部署清单到 ServerData/（可选 --secret 生成 games.json.sig）
python .\tools\deploy.py --secret my-dev-secret

# 2) 启动本地静态 HTTP 服务（默认 http://127.0.0.1:8080）
python .\tools\serve_hotupdate.py
```

## 运行时回退顺序

1. `Saved/HotUpdate/games.json`（原子写入的热更缓存，主文件损坏时自动尝试 `.bak` 恢复）
2. `Content/Games/games.json`（工程内置兜底清单）
