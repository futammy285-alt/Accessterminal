#include "voice_manager_alsa.h"
#include <QDebug>
#include <QFile>
#include <QMutexLocker>
#include <QThread>

#ifdef Q_OS_LINUX
PlaybackThread::PlaybackThread(VoiceManagerALSA *manager)
    : QThread(manager)
    , m_manager(manager)
{
}

PlaybackThread::~PlaybackThread()
{
}

void PlaybackThread::run()
{
    if (m_manager) {
        m_manager->playbackThreadFunc();
    }
}
#endif

VoiceManagerALSA::VoiceManagerALSA(QObject *parent)
    : VoiceManager(parent)
#ifdef Q_OS_LINUX
    , m_playbackHandle(nullptr)
    , m_hwParams(nullptr)
    , m_playbackThread(nullptr)
    , m_isPlaying(false)
#endif
{
}

VoiceManagerALSA::~VoiceManagerALSA()
{
    release();
}

bool VoiceManagerALSA::initialize()
{
#ifdef Q_OS_LINUX
    qDebug() << "VoiceManagerALSA: Initializing...";

    if (!openPlaybackDevice()) {
        return false;
    }

    if (!configurePlaybackDevice()) {
        closePlaybackDevice();
        return false;
    }

    if (!m_playbackThread) {
        m_playbackThread = new PlaybackThread(this);
        m_playbackThread->start();
    }

    qDebug() << "VoiceManagerALSA: Initialized successfully";
    return true;
#else
    qWarning() << "VoiceManagerALSA: Not supported on this platform";
    return false;
#endif
}

void VoiceManagerALSA::release()
{
#ifdef Q_OS_LINUX
    stop();

    if (m_playbackThread) {
        m_playbackThread->requestInterruption();
        m_playbackThread->wait();
        delete m_playbackThread;
        m_playbackThread = nullptr;
    }

    closePlaybackDevice();
    qDebug() << "VoiceManagerALSA: Released";
#endif
}

bool VoiceManagerALSA::playVoice(VoiceType type)
{
#ifdef Q_OS_LINUX
    if (m_mute) {
        return false;
    }

    if (m_voiceFiles.contains(type)) {
        const QString filePath = m_voiceFiles.value(type);
        return playVoice(filePath);
    }

    qWarning() << "VoiceManagerALSA: Voice type not found:" << type;
    return false;
#else
    Q_UNUSED(type);
    return false;
#endif
}

bool VoiceManagerALSA::playVoice(const QString &filePath)
{
#ifdef Q_OS_LINUX
    if (m_mute) {
        return false;
    }

    if (filePath.isEmpty()) {
        qWarning() << "VoiceManagerALSA: Empty file path";
        return false;
    }

    if (!QFile::exists(filePath)) {
        qWarning() << "VoiceManagerALSA: File not found:" << filePath;
        return false;
    }

    stop();

    {
        QMutexLocker locker(&m_playbackMutex);
        m_currentFile = filePath;
        m_isPlaying = true;
    }

    qDebug() << "VoiceManagerALSA: Playing:" << filePath;
    return true;
#else
    Q_UNUSED(filePath);
    return false;
#endif
}

void VoiceManagerALSA::stop()
{
#ifdef Q_OS_LINUX
    {
        QMutexLocker locker(&m_playbackMutex);
        m_isPlaying = false;
        m_currentFile.clear();
    }

    if (m_playbackHandle) {
        snd_pcm_drop(m_playbackHandle);
        snd_pcm_prepare(m_playbackHandle);
    }

    qDebug() << "VoiceManagerALSA: Stopped";
#endif
}

void VoiceManagerALSA::setVolume(int volume)
{
    m_volume = qBound(0, volume, 100);
    qDebug() << "VoiceManagerALSA: Volume set to:" << m_volume;
}

int VoiceManagerALSA::getVolume() const
{
    return m_volume;
}

void VoiceManagerALSA::setMute(bool mute)
{
    m_mute = mute;
    if (m_mute) {
        stop();
    }
    qDebug() << "VoiceManagerALSA: Mute set to:" << m_mute;
}

bool VoiceManagerALSA::isMute() const
{
    return m_mute;
}

#ifdef Q_OS_LINUX
bool VoiceManagerALSA::openPlaybackDevice()
{
    int err = snd_pcm_open(&m_playbackHandle, "default", SND_PCM_STREAM_PLAYBACK, 0);
    if (err < 0) {
        qWarning() << "VoiceManagerALSA: Failed to open playback device:" << snd_strerror(err);
        return false;
    }

    qDebug() << "VoiceManagerALSA: Opened playback device";
    return true;
}

bool VoiceManagerALSA::configurePlaybackDevice()
{
    int err = snd_pcm_hw_params_malloc(&m_hwParams);
    if (err < 0) {
        qWarning() << "VoiceManagerALSA: Failed to allocate hardware parameters:" << snd_strerror(err);
        return false;
    }

    err = snd_pcm_hw_params_any(m_playbackHandle, m_hwParams);
    if (err < 0) {
        qWarning() << "VoiceManagerALSA: Failed to initialize hardware parameters:" << snd_strerror(err);
        snd_pcm_hw_params_free(m_hwParams);
        m_hwParams = nullptr;
        return false;
    }

    err = snd_pcm_hw_params_set_access(m_playbackHandle, m_hwParams, SND_PCM_ACCESS_RW_INTERLEAVED);
    if (err < 0) {
        qWarning() << "VoiceManagerALSA: Failed to set access:" << snd_strerror(err);
        snd_pcm_hw_params_free(m_hwParams);
        m_hwParams = nullptr;
        return false;
    }

    err = snd_pcm_hw_params_set_format(m_playbackHandle, m_hwParams, SND_PCM_FORMAT_S16_LE);
    if (err < 0) {
        qWarning() << "VoiceManagerALSA: Failed to set format:" << snd_strerror(err);
        snd_pcm_hw_params_free(m_hwParams);
        m_hwParams = nullptr;
        return false;
    }

    unsigned int rate = 44100;
    err = snd_pcm_hw_params_set_rate_near(m_playbackHandle, m_hwParams, &rate, nullptr);
    if (err < 0) {
        qWarning() << "VoiceManagerALSA: Failed to set rate:" << snd_strerror(err);
        snd_pcm_hw_params_free(m_hwParams);
        m_hwParams = nullptr;
        return false;
    }

    unsigned int channels = 2;
    err = snd_pcm_hw_params_set_channels(m_playbackHandle, m_hwParams, channels);
    if (err < 0) {
        qWarning() << "VoiceManagerALSA: Failed to set channels:" << snd_strerror(err);
        snd_pcm_hw_params_free(m_hwParams);
        m_hwParams = nullptr;
        return false;
    }

    err = snd_pcm_hw_params(m_playbackHandle, m_hwParams);
    if (err < 0) {
        qWarning() << "VoiceManagerALSA: Failed to set hardware parameters:" << snd_strerror(err);
        snd_pcm_hw_params_free(m_hwParams);
        m_hwParams = nullptr;
        return false;
    }

    snd_pcm_hw_params_free(m_hwParams);
    m_hwParams = nullptr;

    qDebug() << "VoiceManagerALSA: Configured playback device";
    return true;
}

void VoiceManagerALSA::closePlaybackDevice()
{
    if (m_playbackHandle) {
        snd_pcm_close(m_playbackHandle);
        m_playbackHandle = nullptr;
    }
}

bool VoiceManagerALSA::playWavFile(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "VoiceManagerALSA: Failed to open file:" << filePath;
        return false;
    }

    char header[44];
    if (file.read(header, 44) != 44) {
        qWarning() << "VoiceManagerALSA: Invalid WAV file";
        file.close();
        return false;
    }

    int sampleRate = *reinterpret_cast<int*>(header + 24);
    int channels = *reinterpret_cast<short*>(header + 22);
    int bitsPerSample = *reinterpret_cast<short*>(header + 34);

    qDebug() << "VoiceManagerALSA: WAV file info - Rate:" << sampleRate
             << "Channels:" << channels << "Bits:" << bitsPerSample;

    const int bufferSize = 4096;
    char buffer[bufferSize];

    while (true) {
        {
            QMutexLocker locker(&m_playbackMutex);
            if (!m_isPlaying) {
                break;
            }
        }

        if (file.atEnd()) {
            break;
        }

        qint64 bytesRead = file.read(buffer, bufferSize);
        if (bytesRead <= 0) {
            break;
        }

        int frameBytes = (channels * bitsPerSample) / 8;
        if (frameBytes <= 0) {
            frameBytes = 4;
        }

        int frames = static_cast<int>(bytesRead) / frameBytes;

        int err = snd_pcm_writei(m_playbackHandle, buffer, frames);
        if (err < 0) {
            if (err == -EPIPE) {
                snd_pcm_prepare(m_playbackHandle);
            } else {
                qWarning() << "VoiceManagerALSA: Failed to write to PCM:" << snd_strerror(err);
                break;
            }
        }
    }

    file.close();
    return true;
}

void VoiceManagerALSA::playbackThreadFunc()
{
    while (!QThread::currentThread()->isInterruptionRequested()) {
        QString fileToPlay;

        {
            QMutexLocker locker(&m_playbackMutex);
            if (m_isPlaying && !m_currentFile.isEmpty()) {
                fileToPlay = m_currentFile;
            }
        }

        if (!fileToPlay.isEmpty()) {
            playWavFile(fileToPlay);

            QMutexLocker locker(&m_playbackMutex);
            m_isPlaying = false;
            m_currentFile.clear();
        }

        QThread::msleep(100);
    }
}
#endif

