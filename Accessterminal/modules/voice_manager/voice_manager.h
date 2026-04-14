#ifndef VOICE_MANAGER_H
#define VOICE_MANAGER_H

#include <QObject>
#include <QMediaPlayer>
#include <QSoundEffect>
#include <QMap>

class VoiceManager : public QObject
{
    Q_OBJECT

public:
    enum VoiceType {
        VoiceType_RecognitionSuccess,    // 识别成功
        VoiceType_RecognitionFailed,     // 识别失败
        VoiceType_CallStart,             // 呼叫开始
        VoiceType_CallEnd,               // 呼叫结束
        VoiceType_Lock,                  // 系统锁定
        VoiceType_Unlock,                // 系统解锁
        VoiceType_PowerOn,               // 系统开机
        VoiceType_PowerOff,              // 系统关机
        VoiceType_RegisterSuccess,       // 注册成功
        VoiceType_RegisterFailed,        // 注册失败
        VoiceType_Welcome,               // 欢迎
        VoiceType_SystemReady,           // 系统就绪
        VoiceType_PleaseRegister,        // 请注册
        VoiceType_PleaseVerify,          // 请验证
        VoiceType_Timeout                // 超时
    };

    explicit VoiceManager(QObject *parent = nullptr);
    virtual ~VoiceManager();

    // 初始化
    virtual bool initialize();
    virtual void release();

    // 播放语音
    virtual bool playVoice(VoiceType type);
    virtual bool playVoice(const QString &filePath);

    // 停止播放
    virtual void stop();

    // 音量控制
    virtual void setVolume(int volume); // 0-100
    virtual int getVolume() const;

    // 静音控制
    virtual void setMute(bool mute);
    virtual bool isMute() const;

    // 预加载语音
    bool preloadVoice(VoiceType type, const QString &filePath);

protected:
    QMediaPlayer *m_player;
    QMap<VoiceType, QString> m_voiceFiles;
    int m_volume;
    bool m_mute;

    // 初始化默认语音文件
    void initializeDefaultVoices();
};

#endif // VOICE_MANAGER_H

