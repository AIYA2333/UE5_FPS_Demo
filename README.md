# UE5Demo

Unreal Engine 5.8 的 C++ FPS 玩法演示：玩家角色、敌人 AI（行为树 + 感知）、技能系统（扫描敌人 / 时间停止）、武器基类，技能数值由 DataTable 驱动。

- 引擎版本：**UE 5.8**（`.uproject` 中 `EngineAssociation = "5.8"`）
- 默认关卡：`/Game/Level/M_Demo`
- 默认 GameMode：`BP_DemoGameMode`（C++ 基类 `ADemoGameMode`）
- 输入系统：Enhanced Input

## 环境要求

| 依赖 | 说明 |
|---|---|
| **Unreal Engine 5.8** | 必须 5.8，低版本打不开（含 `.uasset` 版本不兼容） |
| Visual Studio 2022 或 Rider | 需「使用 C++ 的游戏开发」工作负载；`.vsconfig` 已声明所需组件，可在 VS 安装器里「导入配置」 |
| Git + Git LFS | 资源文件全部走 LFS，缺 LFS 拉下来只有指针 |

## 首次获取与运行

```bash
# 1. 克隆：先跳过 LFS 自动下载（国内访问 LFS 节点常被限速到几十 KB/s）
GIT_LFS_SKIP_SMUDGE=1 git clone https://github.com/AIYA2333/UE5_FPS_Demo.git
cd UE5_FPS_Demo

# 2. 按需拉取资源，全量约 184 MB
git lfs pull --include="Content/*"

#    只要某一部分时，用更精确的路径，下载量小得多：
#    git lfs pull --include="Content/Weapons/*"
```

3. 右键 `UE5Demo.uproject` → **Generate Visual Studio project files**
4. 打开 `UE5Demo.sln`，选 `Development Editor | Win64` → 生成
5. 双击 `UE5Demo.uproject`，默认载入 `M_Demo`

> 仓库**不包含** `Binaries/` `Intermediate/` `Saved/` `DerivedDataCache/` `*.sln`，这些由引擎与 Visual Studio 重新生成。
> 首次打开若提示「模块缺失，是否重新构建」，选 **是** 即可。

## 工程配置

| 项 | 值 |
|---|---|
| 模块 | `UE5Demo`（`Source/UE5Demo/UE5Demo.Build.cs`） |
| 依赖模块 | `Core` `CoreUObject` `Engine` `InputCore` **`EnhancedInput`** **`AIModule`** `NavigationSystem` `GameplayTags` |
| 插件 | `ModelingToolsEditorMode`（编辑器建模工具） |
| 构建设置 | `BuildSettingsVersion.V7`，`EngineIncludeOrderVersion.Unreal5_8` |
| 目标 | `UE5Demo`（Game）、`UE5DemoEditor`（Editor） |
| 输入类 | `EnhancedPlayerInput` + `EnhancedInputComponent` |

## 代码结构

| 文件（`Source/UE5Demo/Public`） | 类型 | 职责 |
|---|---|---|
| `Character/CharacterBase.h` | `ACharacterBase : ACharacter` | 玩家与敌人的公共基类 |
| `Character/MyPlayer.h` | `AMyPlayer : ACharacterBase` | 玩家角色：相机、扫描结果结构体 `FScanResultInfo`、技能触发 |
| `Character/MyEnemy.h` | `AMyEnemy : ACharacterBase` | 敌人角色 |
| `AI/EnemyAIController.h` | `AEnemyAIController : AAIController` | AI 控制器，`AIPerceptionComponent` 视觉感知 |
| `AITask/BTTask_FindPatrolPoint.h` | `UBTTask_FindPatrolPoint : UBTTaskNode` | 行为树任务：寻找巡逻点 |
| `AITask/BTTask_TrackThePlayer.h` | `UBTTask_TrackThePlayer : UBTTaskNode` | 行为树任务：追踪玩家 |
| `Skill/MySkillBase.h` | `UMySkillBase : UObject` | 技能基类，所有主动技能从此派生 |
| `Skill/PlayerSkill/ScanForEnemySkill.h` | `UScanForEnemySkill : UMySkillBase` | 扫描周围敌人 |
| `Skill/PlayerSkill/TimeStopAircraftSkill.h` | `UTimeStopAircraftSkill : UMySkillBase` | 时间停止 + 空中载具 |
| `Skill/AirCraftProjectile.h` | `AAirCraftProjectile : ACharacter` | 空中载具实体 |
| `Skill/SkillData.h` | `FSkillDataRow : FTableRowBase` | 技能表行：`SkillName` / `CooldownTime` / `SkillIcon`，对应 `DT_Skill` |
| `Weapon/WeaponBase.h` | `AWeaponBase : AActor` | 武器基类 |
| `DemoGameMode.h` | `ADemoGameMode : AGameModeBase` | 游戏规则入口 |

## 输入（Enhanced Input）

`Content/Input/`

- `IMC/` —— 输入映射上下文
- `Action/` —— `IA_Move` `IA_Look` `IA_Jump` `IA_Fire` `IA_ScanSkill` `IA_TimeStopSkill`

绑定约定：持续型（移动、视角）用 `Triggered`；布尔型触发（开火、技能）用 `Started` / `Completed`，用 `Triggered` 会导致一次按键反复触发。

## 资源目录

| 目录 | 内容 |
|---|---|
| `Content/AI/Blackboard` | 黑板资源（AI 行为树用） |
| `Content/BluePrint/{Anim,Character,GameMode,NPC_AI,Skill,Weapon}` | 各类蓝图 |
| `Content/Characters/Mannequins` | UE 模板角色：骨骼、网格、贴图 |
| `Content/DataTable/{DT,ST}` | `DT_Skill`、`DT_GameplayTags` 及结构体 |
| `Content/FirstPerson` | 第一人称模板资源（含 `Lvl_FirstPerson.ini` 关卡配置） |
| `Content/Level/M_Demo.umap` | 主关卡 |
| `Content/Material`、`Content/UI`、`Content/Weapons` | 材质、UI、武器资源 |
| `Content/Developers/AIYA` | 个人临时资源目录，可随时清理 |

## Git / LFS 约定

- **走 LFS**：`*.uasset` `*.umap` `*.ubulk` `*.uexp` `*.fbx` `*.png` `*.tga` `*.wav` `*.mp3` `*.exr` `*.hdr` `*.psd`
- **已忽略**：`Binaries/` `Intermediate/` `Saved/` `DerivedDataCache/` `.vs/` `.idea/` `*.sln` `*.slnx` `*.DotSettings.user`
- ⚠️ **不要删除或改写 `.gitattributes`**：一旦 LFS 规则失效，新资源会以普通文件入库，直接撞 GitHub 的 100 MB 单文件限制，且需要 `git lfs migrate` 重写历史才能补救
- 现有历史中已有 549 个 LFS 指针；新增同类资源会自动按规则跟随，**无需**再执行 `git lfs track`

## 常见问题

| 现象 | 解决 |
|---|---|
| 打开工程提示模块缺失 / `.uproject` 打不开 | 右键 `.uproject` → Generate Visual Studio project files，再编译 Editor 目标 |
| 资源只有 133 字节 / 打开后是空的 | 资源没拉下来：`git lfs pull --include="Content/*"` |
| LFS 下载只有几十 KB/s | 国内访问 `objects.githubusercontent.com` 受限。用 `--include` 按需拉，或给 Git 挂代理：`git config --global http.proxy http://127.0.0.1:7890` |
| 提交被拒 `exceeds GitHub's file size limit of 100.00 MB` | 该类型没被 `.gitattributes` 覆盖，`git lfs track "<模式>"` 后重新 `git add` |
| 提交报 `LF will be replaced by CRLF` | 仅提示。本仓库已设 `core.autocrlf=false`，可忽略 |
