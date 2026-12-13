#include "AutoDecoPopup.hpp"
#include <Geode/loader/Mod.hpp>

using namespace geode::prelude;

namespace autodeco {

AutoDecoPopup* AutoDecoPopup::create(EditorUI* editorUI) {
    auto* ret = new AutoDecoPopup();
    if (ret && ret->init(editorUI)) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool AutoDecoPopup::init(EditorUI* editorUI) {
    if (!Popup::init(380.f, 250.f)) return false;
    m_editorUI = editorUI;
    m_options.styleKey = Mod::get()->getSettingValue<std::string>("default-style");
    this->setTitle("AutoDeco AI (Geode 6.1.0)");

    auto winSize = m_mainLayer->getContentSize();

    m_promptInput = TextInput::create(320.f, "Prompt: e.g. neon blue & pink cyberpunk");
    m_promptInput->setPosition({winSize.width / 2.f, winSize.height - 62.f});
    m_mainLayer->addChild(m_promptInput);

    // 8 Style buttons grid
    auto* styleMenu = CCMenu::create();
    styleMenu->setPosition({winSize.width / 2.f, winSize.height - 122.f});
    auto const& presets = getStylePresets();
    for (size_t i = 0; i < presets.size(); ++i) {
        auto* spr = ButtonSprite::create(std::string(presets[i].name).c_str(), 120, true, "bigFont.fnt", "GJ_button_01.png", 26.f, 0.35f);
        auto* btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(AutoDecoPopup::onStyleButton));
        btn->setTag(static_cast<int>(i));
        float col = static_cast<float>(i % 4) - 1.5f;
        float row = (i < 4) ? 0.6f : -0.6f;
        btn->setPosition({col * 86.f, row * 28.f});
        styleMenu->addChild(btn);
    }
    m_mainLayer->addChild(styleMenu);

    auto* selToggle = CCMenuItemToggler::createWithStandardSprites(
        this, menu_selector(AutoDecoPopup::onToggleSelectedOnly), 0.7f
    );
    auto* trigToggle = CCMenuItemToggler::createWithStandardSprites(
        this, menu_selector(AutoDecoPopup::onToggleTriggers), 0.7f
    );
    trigToggle->toggle(true);

    auto* optsMenu = CCMenu::create();
    optsMenu->setPosition({winSize.width / 2.f, 68.f});
    selToggle->setPosition({-90.f, 0.f});
    trigToggle->setPosition({30.f, 0.f});
    optsMenu->addChild(selToggle);
    optsMenu->addChild(trigToggle);
    m_mainLayer->addChild(optsMenu);

    auto* selLbl = CCLabelBMFont::create("Selected Only", "bigFont.fnt");
    selLbl->setScale(0.32f);
    selLbl->setPosition({winSize.width / 2.f - 42.f, 68.f});
    m_mainLayer->addChild(selLbl);

    auto* trigLbl = CCLabelBMFont::create("Triggers 20-24", "bigFont.fnt");
    trigLbl->setScale(0.32f);
    trigLbl->setPosition({winSize.width / 2.f + 86.f, 68.f});
    m_mainLayer->addChild(trigLbl);

    auto* applySpr = ButtonSprite::create("Apply Auto-Deco", "goldFont.fnt", "GJ_button_01.png", 0.8f);
    auto* applyBtn = CCMenuItemSpriteExtra::create(applySpr, this, menu_selector(AutoDecoPopup::onGenerate));
    auto* bottomMenu = CCMenu::createWithItem(applyBtn);
    bottomMenu->setPosition({winSize.width / 2.f, 34.f});
    m_mainLayer->addChild(bottomMenu);

    m_statusLabel = CCLabelBMFont::create("Ready (Offline + Cloud AI Hybrid)", "chatFont.fnt");
    m_statusLabel->setScale(0.6f);
    m_statusLabel->setPosition({winSize.width / 2.f, winSize.height - 86.f});
    m_mainLayer->addChild(m_statusLabel);

    return true;
}

void AutoDecoPopup::onStyleButton(CCObject* sender) {
    int idx = static_cast<CCNode*>(sender)->getTag();
    auto const& presets = getStylePresets();
    if (idx >= 0 && idx < static_cast<int>(presets.size())) {
        m_options.styleKey = std::string(presets[idx].key);
        m_statusLabel->setString(fmt::format("Style: {}", presets[idx].name).c_str());
    }
}

void AutoDecoPopup::onToggleSelectedOnly(CCObject* sender) {
    m_options.selectedOnly = !static_cast<CCMenuItemToggler*>(sender)->isToggled();
}

void AutoDecoPopup::onToggleTriggers(CCObject* sender) {
    m_options.autoTriggers = !static_cast<CCMenuItemToggler*>(sender)->isToggled();
}

void AutoDecoPopup::onGenerate(CCObject*) {
    m_options.prompt = m_promptInput ? m_promptInput->getString() : "";
    auto preview = AutoDecoEngine::generate(m_editorUI, m_options);

    AIRequestParams req;
    req.provider = Mod::get()->getSettingValue<std::string>("ai-provider");
    req.apiKey = Mod::get()->getSettingValue<std::string>("api-key");
    req.customEndpoint = Mod::get()->getSettingValue<std::string>("custom-endpoint");
    req.styleKey = m_options.styleKey;
    req.prompt = m_options.prompt;
    req.layoutSummaryJson = preview.report.toSummaryJson();

    m_statusLabel->setString("Generating...");
    m_aiClient.requestPalette(req, [this](std::optional<StylePalette> aiPalette, std::string note) {
        auto result = AutoDecoEngine::generate(m_editorUI, m_options, aiPalette);
        int count = AutoDecoEngine::applyToEditor(m_editorUI, result);
        m_statusLabel->setString(fmt::format("Spawned {} objs ({})", count, note).c_str());
    });
}

} // namespace autodeco
