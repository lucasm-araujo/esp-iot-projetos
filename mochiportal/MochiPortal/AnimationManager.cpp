#include "AnimationManager.h"

const AnimationFrame AnimationManager::CARINHO_FRAMES[2] = {
    { FACE_SMILE,   1500 },
    { FACE_DEFAULT, 0    }
};

const AnimationFrame AnimationManager::SOCO_FRAMES[4] = {
    { FACE_ANGRY,   600  },
    { FACE_DEFAULT, 300  },
    { FACE_SMILE,   800  },
    { FACE_DEFAULT, 0    }
};

const AnimationFrame AnimationManager::UWU_FRAMES[2] = {
    { FACE_UWU,     2500 },
    { FACE_DEFAULT, 0    }
};

const AnimationFrame AnimationManager::DORMIR_FRAMES[1] = {
    { FACE_SLEEPY,  0    }
};

const AnimationFrame AnimationManager::ACORDAR_FRAMES[3] = {
    { FACE_DEFAULT, 100  },
    { FACE_SMILE,   500  },
    { FACE_DEFAULT, 0    }
};

const AnimationFrame AnimationManager::PORTAL_FRAMES[4] = {
    { FACE_UWU,     300  },
    { FACE_DEFAULT, 150  },
    { FACE_UWU,     300  },
    { FACE_DEFAULT, 0    }
};

AnimationManager::AnimationManager()
    : _face(nullptr)
    , _active(false)
    , _sleeping(false)
    , _currentAnim(ANIM_NONE)
    , _frameIndex(0)
    , _frameCount(0)
    , _frameStart(0)
    , _frames(nullptr)
{
}

void AnimationManager::begin(FaceManager& face) {
    _face = &face;
}

void AnimationManager::play(AnimationType type) {
    if (!_face) return;
    if (type == ANIM_NONE) return;

    _currentAnim = type;
    loadFrames(type);

    if (_frameCount == 0) return;

    _active = true;
    _frameIndex = 0;
    _frameStart = millis();

    FaceType firstFace = _frames[0].face;
    _face->showFace(firstFace);

    if (type == ANIM_DORMIR) {
        _sleeping = true;
    } else {
        _sleeping = false;
    }
}

void AnimationManager::update() {
    if (!_active || !_face || !_frames) return;

    unsigned long now = millis();
    uint16_t duration = _frames[_frameIndex].durationMs;

    if (duration == 0) {
        _active = false;
        return;
    }

    if (now - _frameStart >= duration) {
        _frameIndex++;

        if (_frameIndex >= _frameCount) {
            _active = false;
            return;
        }

        _face->showFace(_frames[_frameIndex].face);
        _frameStart = now;
    }
}

bool AnimationManager::isPlaying() {
    return _active;
}

bool AnimationManager::isSleeping() {
    return _sleeping;
}

void AnimationManager::stop() {
    _active = false;
    _sleeping = false;
    if (_face) {
        _face->showFace(FACE_DEFAULT);
    }
}

void AnimationManager::loadFrames(AnimationType type) {
    switch (type) {
    case ANIM_CARINHO:
        _frames = CARINHO_FRAMES;
        _frameCount = sizeof(CARINHO_FRAMES) / sizeof(CARINHO_FRAMES[0]);
        break;
    case ANIM_SOCO:
        _frames = SOCO_FRAMES;
        _frameCount = sizeof(SOCO_FRAMES) / sizeof(SOCO_FRAMES[0]);
        break;
    case ANIM_UWU:
        _frames = UWU_FRAMES;
        _frameCount = sizeof(UWU_FRAMES) / sizeof(UWU_FRAMES[0]);
        break;
    case ANIM_DORMIR:
        _frames = DORMIR_FRAMES;
        _frameCount = sizeof(DORMIR_FRAMES) / sizeof(DORMIR_FRAMES[0]);
        break;
    case ANIM_ACORDAR:
        _frames = ACORDAR_FRAMES;
        _frameCount = sizeof(ACORDAR_FRAMES) / sizeof(ACORDAR_FRAMES[0]);
        break;
    case ANIM_PORTAL:
        _frames = PORTAL_FRAMES;
        _frameCount = sizeof(PORTAL_FRAMES) / sizeof(PORTAL_FRAMES[0]);
        break;
    default:
        _frames = nullptr;
        _frameCount = 0;
        break;
    }
}
