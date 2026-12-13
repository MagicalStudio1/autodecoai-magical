#pragma once

#include "../ai/AIClient.hpp"
#include "../deco/AutoDecoEngine.hpp"
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>

namespace autodeco {

class AutoDecoPopup : public geode::Popup<EditorUI*> {
protected:
    EditorUI* m_editorUI = nullptr;
    DecoOptions m_options;
    AIClient m_aiClient;
    geode::TextInput* m_promptInput = nullptr;
    cocos2d::CCLabelBMFont* m_statusLabel = nullptr;

    bool setup(EditorUI* editorUI) override;
    void onStyleButton(cocos2d::CCObject* sender);
    void onToggleSelectedOnly(cocos2d::CCObject* sender);
    void onToggleTriggers(cocos2d::CCObject* sender);
    void onGenerate(cocos2d::CCObject*);

public:
    static AutoDecoPopup* create(EditorUI* editorUI);
};

} // namespace autodeco
