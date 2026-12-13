#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include "ui/AutoDecoPopup.hpp"

using namespace geode::prelude;

class $modify(AutoDecoEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) {
            return false;
        }

        auto* spr = ButtonSprite::create(
            "AI Deco",
            "goldFont.fnt",
            "GJ_button_05.png",
            0.75f
        );
        auto* btn = CCMenuItemSpriteExtra::create(
            spr,
            this,
            menu_selector(AutoDecoEditorUI::onOpenAutoDeco)
        );
        btn->setID("autodeco-ai-button"_spr);

        if (auto* menu = this->getChildByID("undo-menu")) {
            menu->addChild(btn);
            menu->updateLayout();
        } else if (auto* settingsMenu = this->getChildByID("settings-menu")) {
            settingsMenu->addChild(btn);
            settingsMenu->updateLayout();
        } else {
            auto* fallback = CCMenu::create();
            fallback->setID("autodeco-menu"_spr);
            fallback->setPosition({84.f, CCDirector::sharedDirector()->getWinSize().height - 32.f});
            fallback->addChild(btn);
            this->addChild(fallback, 20);
        }

        return true;
    }

    void onOpenAutoDeco(CCObject*) {
        if (auto* popup = autodeco::AutoDecoPopup::create(this)) {
            popup->show();
        }
    }
};
