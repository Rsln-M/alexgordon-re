#pragma once

namespace ag {
// Portable host policy, not recovered game behavior. Loss is sticky until the
// event-loop consumes it, even when a gain arrives in the same event batch.
class HostLifecycle {
public:
    enum class Event { Background, Foreground, FocusLost, FocusGained,
                       AudioLost, AudioGained, GraphicsReset };
    void signal(Event event) {
        switch(event) {
        case Event::Background: interrupted_|=foreground_; foreground_=false; break;
        case Event::Foreground: foreground_=true; break;
        case Event::FocusLost: interrupted_|=focused_; focused_=false; break;
        case Event::FocusGained: focused_=true; break;
        case Event::AudioLost: interrupted_|=audio_; audio_=false; break;
        case Event::AudioGained: audio_=true; break;
        case Event::GraphicsReset: interrupted_=true; break;
        }
    }
    bool active() const {return foreground_&&focused_&&audio_;}
    bool foreground() const {return foreground_;}
    bool take_interruption() {const bool value=interrupted_;interrupted_=false;return value;}
private:
    bool foreground_=true,focused_=true,audio_=true,interrupted_=false;
};
} // namespace ag
