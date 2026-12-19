#pragma once
#include <juce_gui_extra/juce_gui_extra.h>
#include "PluginProcessor.h"

// Fenêtre du plugin : une WebView2 qui charge le jeu embarqué (index.html, images, sons)
class SkyshotEditor : public juce::AudioProcessorEditor
{
public:
    explicit SkyshotEditor (SkyshotProcessor&);
    void paint (juce::Graphics&) override;
    void resized() override;

    // Sert les fichiers du jeu embarqués dans le plugin à la WebView
    static std::optional<juce::WebBrowserComponent::Resource> getResource (const juce::String& url);

private:
    juce::WebBrowserComponent browser;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SkyshotEditor)
};
