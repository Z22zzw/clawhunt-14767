# DELIVERY — #14767 暖风屋顶（Roofline）

## 实际结果

2026-12-30 实际 UE5.9 Windows 原生验证已通过，独立视觉亲验 ≥80 放行。两套工程编译、原生规则回放、Windows打包和实机胜负路线均exit0。17张唯一像素原图，2圈12门即使剩18.9秒仍判负；2圈13门剩21.7秒判胜。

- [可编辑起始工程](Starter/RooflineStarter/RooflineStarter.uproject)
- [可玩参考工程](Reference/Roofline/Roofline.uproject)
- [需求原文](Original.md) · [来源说明](Rights.md) · [重新构建脚本](Verify/RebuildNative.ps1)
- [真实输入/打包/测试索引](Evidence/NativeIndex.json) · [最终运行退出](Evidence/Play/exit.json) · [UE原生规则结果](Evidence/tests/Report/index.json) · [完整实机原图](Evidence/Frames) · [文件哈希与去敏清单](Evidence/Manifest.json)。

## 如何运行、复验和构建

安装合法 UE 5.9、Visual Studio 2022 17.14+ 或 Visual Studio 2026 18.0+ 的适用 C++ 工具链、Windows SDK 10.0.22621 或以上、.NET Framework 4.8 SDK。以参考工程 .uproject 打开编辑器，点击 Play，按画面底栏键位开始、试玩。可在 UE Automation 测试中运行 Arcade.Roofline.RulesReplay。Windows PowerShell 从仓库根目录执行：
    
    powershell -NoProfile -File Verify/RebuildNative.ps1 -EngineRoot "E:\UnrealEditor"

替换为本机实际引擎安装路径。相对路径脚本按已验证的原生构建参数整理，已经执行并有回执的是 Evidence 中记录的原始构建/测试，而非声称这个发布副本已重新下载复跑。Windows 打包成功后，在 LocalBuild/Archive/Windows 启动 Roofline.exe。

## Windows 成品公开边界

原始Windows包已真实打包并完整游戏实测，原始EXE/PAK的哈希、字节和运行回执在 NativeIndex 中。因原始编译产物内有本机工程路径，按交付方要求，**原始 EXE/PDB/PAK 不随公共仓库、也不随 Release 公开**。源码参考工程可编辑、Play及重新打包；没有附独立可下载EXE。临时缓存和调试符号不入仓。保留本地原始文件，公开日志仅对绝对本机路径和个人标识去敏；清单记录原件及副本各自SHA-256，不把去敏副本冒充原始。截图原图未改。

所述视觉亲验不等于买家验收或回款。
