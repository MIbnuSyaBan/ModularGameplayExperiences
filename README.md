# ModularGameplayExperiences

Loads data-driven gameplay experiences and their feature actions at runtime.

## Integration

Start with ModularExperienceDefinition and ModularExperienceActionSet. Follow ModularExperienceManager to see how the selected experience is loaded.

## Installation

For a working example, clone [LyraFrameworkPublic](https://github.com/MIbnuSyaBan/LyraFrameworkPublic) with its submodules. To integrate this plugin separately, place the repository in `Plugins/ModularGameplayExperiences`, enable `ModularGameplayExperiences` in your project and rebuild the editor target with Unreal Engine 5.9.

**Plugin dependencies declared in [ModularGameplayExperiences.uplugin](ModularGameplayExperiences.uplugin)**

[CommonGame](https://github.com/MIbnuSyaBan/CommonGame), [CommonLoadingScreen](https://github.com/MIbnuSyaBan/CommonLoadingScreen), [CommonUser](https://github.com/MIbnuSyaBan/CommonUser), [GameplayMessageRouter](https://github.com/MIbnuSyaBan/GameplayMessageRouter), [ModularGameplayActors](https://github.com/MIbnuSyaBan/ModularGameplayActors), [ModularGameplayData](https://github.com/MIbnuSyaBan/ModularGameplayData), GameplayAbilities

## Credits

Original plugin by [Chronicler Software](https://github.com/chronicler-software). This repository contains the version maintained for [LyraFrameworkPublic](https://github.com/MIbnuSyaBan/LyraFrameworkPublic). The framework builds on Epic Games' [Lyra Starter Game](https://dev.epicgames.com/documentation/en-us/unreal-engine/lyra-sample-game-in-unreal-engine) and integrates modular plugins by [Chronicler Software](https://github.com/chronicler-software).

Existing copyright and license notices apply to their respective files.
