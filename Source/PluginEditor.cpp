#include "PluginEditor.h"
#include "BinaryData.h"
#include <cstdlib>

namespace
{
    juce::String mimeFor (const juce::String& name)
    {
        if (name.endsWithIgnoreCase (".html")) return "text/html";
        if (name.endsWithIgnoreCase (".webp")) return "image/webp";
        if (name.endsWithIgnoreCase (".mp3"))  return "audio/mpeg";
        if (name.endsWithIgnoreCase (".js"))   return "text/javascript";
        if (name.endsWithIgnoreCase (".css"))  return "text/css";
        return "application/octet-stream";
    }

    // Dossier de données de la WebView (sauvegarde du pseudo, des réglages, de l'arme) : dans AppData, accessible en écriture
    juce::File webDataFolder()
    {
        return juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
                   .getChildFile ("BUYORBEALOSER").getChildFile ("SkyshotV2");
    }

    juce::WebBrowserComponent::Options browserOptions()
    {
       #if JUCE_WINDOWS
        // Le son du jeu doit démarrer même quand on lance la partie à la manette (pas de clic = pas de "geste" pour le navigateur)
        _wputenv_s (L"WEBVIEW2_ADDITIONAL_BROWSER_ARGUMENTS", L"--autoplay-policy=no-user-gesture-required");
       #endif
        return juce::WebBrowserComponent::Options{}
            .withBackend (juce::WebBrowserComponent::Options::Backend::webview2)
            .withWinWebView2Options (juce::WebBrowserComponent::Options::WinWebView2{}
                                         .withUserDataFolder (webDataFolder())
                                         .withBackgroundColour (juce::Colours::black))
            .withNativeIntegrationEnabled()
            .withKeepPageLoadedWhenBrowserIsHidden()
            .withResourceProvider ([] (const juce::String& url) { return SkyshotEditor::getResource (url); });
    }
}

std::optional<juce::WebBrowserComponent::Resource> SkyshotEditor::getResource (const juce::String& url)
{
    // "/" -> index.html ; "/sfx/m4.mp3" -> m4.mp3 (les noms de fichiers sont uniques)
    auto path = url.upToFirstOccurrenceOf ("?", false, false);
    auto file = path.fromLastOccurrenceOf ("/", false, false);
    if (file.isEmpty())
        file = "index.html";

    for (int i = 0; i < BinaryData::namedResourceListSize; ++i)
    {
        if (file == BinaryData::originalFilenames[i])
        {
            int size = 0;
            if (auto* data = BinaryData::getNamedResource (BinaryData::namedResourceList[i], size))
            {
                std::vector<std::byte> bytes ((size_t) size);
                std::memcpy (bytes.data(), data, (size_t) size);
                return juce::WebBrowserComponent::Resource { std::move (bytes), mimeFor (file) };
            }
        }
    }
    return std::nullopt;
}

SkyshotEditor::SkyshotEditor (SkyshotProcessor& p)
    : AudioProcessorEditor (p), browser (browserOptions())
{
    addAndMakeVisible (browser);
    setResizable (true, true);
    setResizeLimits (800, 450, 3840, 2160);
    setSize (1280, 720);
    browser.goToURL (juce::WebBrowserComponent::getResourceProviderRoot());
}

void SkyshotEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colours::black);
}

void SkyshotEditor::resized()
{
    browser.setBounds (getLocalBounds());
}
