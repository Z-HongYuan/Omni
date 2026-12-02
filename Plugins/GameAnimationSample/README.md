# Game Animation Sample Plugin Package

## Omni 本地集成

此包使用 Epic 的 UE 5.8 示例资产，插件描述和安装器已适配到 Omni 的 UE 5.9。安装后可在编辑器中打开 `/GameAnimationSample/Levels/DefaultLevel`；Omni 的启动地图和 GameMode 不变。

下方的 UE 5.8 说明来自上游工具包。用于更新 Omni 的新包必须先适配 `5.9.0` 插件描述、同步安装器并重新生成文件校验清单；不要直接使用上游生成的 UE 5.8 包覆盖此安装。此分支含 Epic/Fab 原始资产，仅在本地使用。

Prepared by **Axchemy Studios - Marcio Vale CEO**.

- Website: https://www.axchemy.com/
- GitHub: https://github.com/marciocamello

This package turns the Epic GameAnimationSample project into an installable Unreal Engine plugin workflow for community use.

See TECHNICAL_README.md for the full step-by-step setup and integration guide.

## Requirements

- Unreal Engine 5.8
- Access to the original Epic Game Animation Sample content
- A host project where project plugins and config merges are allowed

## Build

pwsh -File .\Build-GameAnimationSamplePlugin.ps1 -ProjectRoot "<path-to-your-local-GameAnimationSample>" (from the **cloned toolkit repository root**, not from inside this generated plugin)

## Install

pwsh -File .\Tools\Install-GameAnimationSampleToProject.ps1 -HostProject "<path-to-host.uproject>" -PackageRoot "<path-to-your-local-GameAnimationSample>\Development\Plugins\GameAnimationSample"

## Update

pwsh -File .\Tools\Update-GameAnimationSampleInProject.ps1 -HostProject "<path-to-host.uproject>" -PackageRoot "<path-to-your-local-GameAnimationSample>\Development\Plugins\GameAnimationSample"

## Notes

- Host INI settings and existing map paths are preserved. Existing AssetManager Map/PrimaryAssetLabel directory arrays are extended once, without adding a second entry of the same type.
- Install/update snapshot the host .uproject and managed INI files and restore them if a step fails.
- The default mode does not replace your host project's default map.
- Asset package redirects are generated as a compatibility layer for legacy /Game/... references.
