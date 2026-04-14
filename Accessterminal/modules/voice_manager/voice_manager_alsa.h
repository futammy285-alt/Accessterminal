#ifndef VOICE_MANAGER_ALSA_H
#define VOICE_MANAGER_ALSA_H

#include "voice_manager.h"
#include <QThread>
#include <QMutex>

#ifdef Q_OS_LINUX
#include <alsa/asoundlib.h>
#endif

class VoiceManagerALSA;

#ifdef Q_OS_LINUX
class PlaybackThread : public QThread
{
    Q_OBJECT

public:
    explicit PlaybackThread(VoiceManagerALSA *manager);
    ~PlaybackThread() override;

protected:
    void run() override;

private:
    VoiceManagerALSA *m_manager;
};
#endif

class VoiceManagerALSA : public VoiceManager
{
    Q_OBJECT

public:
    explicit VoiceManagerALSA(QObject *parent = nullptr);
    ~VoiceManagerALSA() override;

    // 初始化
    bool initialize() override;
    void release() override;

    // 播放语音
    bool playVoice(VoiceType type) override;
    bool playVoice(const QString &filePath) override;

    // 停止播放
    void stop() override;

    // 音量控制
    void setVolume(int volume) override;
    int getVolume() const override;

    // 静音控制
    void setMute(bool mute) override;
    bool isMute() const override;

private:
#ifdef Q_OS_LINUX
    friend class PlaybackThread;

    snd_pcm_t *m_playbackHandle;
    snd_pcm_hw_params_t *m_hwParams;

    PlaybackThread *m_playbackThread;
    QMutex m_playbackMutex;
    bool m_isPlaying;

    bool openPlaybackDevice();
    bool configurePlaybackDevice();
    void closePlaybackDevice();
    bool playWavFile(const QString &filePath);
    void playbackThreadFunc();
#endif

    QString m_currentFile;
};

#endif // VOICE_MANAGER_ALSA_H

