#include "NoteManager.h"
#include <algorithm>

NoteManager::NoteManager()
{

}

NoteManager::~NoteManager()
{

}

void NoteManager::Init(const char* scorePath)
{
    m_Notes.clear();

    constexpr float NOTE_Y = 650.0f;

    if (!m_ScoreLoader.Load(scorePath))
    {
        printfDx("SCORE LOAD FAILED: %s\n", scorePath);
        return;
    }

    const auto& score = m_ScoreLoader.GetScore();

    printfDx(
        "SCORE LOAD SUCCESS: %s / NoteCount: %d\n",
        scorePath,
        (int)score.size()
    );

    for (const auto& note : score)
    {
        AddNote(
            note.HitTime,
            note.Type,
            NOTE_Y,
            note.Duration
        );
    }
}

void NoteManager::Update(float currentTime)
{
    for (auto& note : m_Notes)
    {
        note.Update(currentTime);
    }

    m_Notes.erase(std::remove_if(m_Notes.begin(),m_Notes.end(),[](const Note& note)
            {
                return note.IsDead() || note.IsJudge();
            }),m_Notes.end());
}

void NoteManager::Draw()
{
    // ノーツ
    for (auto& note : m_Notes)
    {
        note.Draw();
    }

    // デバッグ
    //DrawFormatString(20,20,GetColor(255, 255, 255),"Note Count : %d",(int)m_Notes.size());
}

void NoteManager::AddNote(float hitTime, NoteType type, float y, float duration)
{
    Note note;

    note.Create(hitTime, type, y, -1, duration);

    m_Notes.push_back(note);
}

void NoteManager::Clear()
{
    m_Notes.clear();
}

Note* NoteManager::GetFirstNote()
{
    if (m_Notes.empty())
    {
        return nullptr;
    }

    return &m_Notes.front();
}

Note* NoteManager::GetJudgeNote()
{
    for (auto& note : m_Notes)
    {
        if (note.IsJudge())
        {
            continue;
        }

        if (note.IsDelete())
        {
            continue;
        }

        return &note;
    }

    return nullptr;
}

Note* NoteManager::GetJudgeNote(NoteType type)
{
    for (auto& note : m_Notes)
    {
        if (note.IsJudge())
        {
            continue;
        }

        if (note.IsDelete())
        {
            continue;
        }

        if (note.GetType() == type)
        {
            return &note;
        }
    }

    return nullptr;
}

bool NoteManager::AutoMiss(float currentTime)
{
    if (m_Notes.empty())
    {
        return false;
    }

    Note& note = m_Notes.front();

    if (note.IsJudge() || note.IsDelete())
    {
        return false;
    }

    // 連打ノーツは終了時刻まで自動MISSにしない
    if (note.GetType() == RENDAN)
    {
        return false;
    }

    // GOOD判定を過ぎても押されなかったらMISS
    if (currentTime > note.GetHitTime() + 0.20f)
    {
        note.SetDelete(true);
        return true;
    }

    return false;
}