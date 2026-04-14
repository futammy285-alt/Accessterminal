#include "voice_manager.h"
#include <QDebug>
#include <QDir>
#include <QStandardPaths>
#include <QUrl>

VoiceManager::VoiceManager(QObject *parent)
    : QObject(parent)
    , m_player(new QMediaPlayer(this))
    , m_volume(80)
    , m_mute(false)
{
    m_player->setVolume(m_volume);
    initializeDefaultVoices();
}

VoiceManager::~VoiceManager()
{
    release();
}

bool VoiceManager::initialize()
{
    qDebug() << "VoiceManager: Initialized";
    return true;
}

void VoiceManager::release()
{
    stop();
    qDebug() << "VoiceManager: Released";
}

bool VoiceManager::playVoice(VoiceType type)
{
    if (m_mute) {
        return false;
    }

    if (m_voiceFiles.contains(type)) {
        const QString filePath = m_voiceFiles.value(type);
        return playVoice(filePath);
    }

    qWarning() << "VoiceManager: Voice type not found:" << type;
    return false;
}

bool VoiceManager::playVoice(const QString &filePath)
{
    if (m_mute) {
        return false;
    }

    if (filePath.isEmpty()) {
        qWarning() << "VoiceManager: Empty file path";
        return false;
    }

    stop();

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    m_player->setSource(QUrl::fromLocalFile(filePath));
#else
    m_player->setMedia(QUrl::fromLocalFile(filePath));
#endif

    m_player->play();

    qDebug() << "VoiceManager: Playing:" << filePath;
    return true;
}

void VoiceManager::stop()
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    if (m_player->playbackState() == QMediaPlayer::PlayingState) {
        m_player->stop();
    }
#else
    if (m_player->state() == QMediaPlayer::PlayingState) {
        m_player->stop();
    }
#endif
}

void VoiceManager::setVolume(int volume)
{
    m_volume = qBound(0, volume, 100);
    m_player->setVolume(m_mute ? 0 : m_volume);
    qDebug() << "VoiceManager: Volume set to:" << m_volume;
}

int VoiceManager::getVolume() const
{
    return m_volume;
}

void VoiceManager::setMute(bool mute)
{
    m_mute = mute;
    m_player->setVolume(m_mute ? 0 : m_volume);
    qDebug() << "VoiceManager: Mute set to:" << m_mute;
}

bool VoiceManager::isMute() const
{
    return m_mute;
}

bool VoiceManager::preloadVoice(VoiceType type, const QString &filePath)
{
    m_voiceFiles[type] = filePath;
    qDebug() << "VoiceManager: Preloaded voice:" << type << "=" << filePath;
    return true;
}

void VoiceManager::initializeDefaultVoices()
{
    QString voicePath = "./voices/";

    m_voiceFiles[VoiceType_RecognitionSuccess] = voicePath + "recognition_success.wav";
    m_voiceFiles[VoiceType_RecognitionFailed] = voicePath + "recognition_failed.wav";
    m_voiceFiles[VoiceType_CallStart] = voicePath + "call_start.wav";
    m_voiceFiles[VoiceType_CallEnd] = voicePath + "call_end.wav";
    m_voiceFiles[VoiceType_Lock] = voicePath + "lock.wav";
    m_voiceFiles[VoiceType_Unlock] = voicePath + "unlock.wav";
    m_voiceFiles[VoiceType_PowerOn] = voicePath + "power_on.wav";
    m_voiceFiles[VoiceType_PowerOff] = voicePath + "power_off.wav";
    m_voiceFiles[VoiceType_RegisterSuccess] = voicePath + "register_success.wav";
    m_voiceFiles[VoiceType_RegisterFailed] = voicePath + "register_failed.wav";
    m_voiceFiles[VoiceType_Welcome] = voicePath + "welcome.wav";
    m_voiceFiles[VoiceType_SystemReady] = voicePath + "system_ready.wav";
    m_voiceFiles[VoiceType_PleaseRegister] = voicePath + "please_register.wav";
    m_voiceFiles[VoiceType_PleaseVerify] = voicePath + "please_verify.wav";
    m_voiceFiles[VoiceType_Timeout] = voicePath + "timeout.wav";
}

