#pragma once

namespace fld::test
{

class Log
{
public:
    [[nodiscard]] constexpr int Ctors() const noexcept
    {
        return mCtors;
    }

    [[nodiscard]] constexpr int MoveCtors() const noexcept
    {
        return mMoveCtors;
    }

    [[nodiscard]] constexpr int CopyCtors() const noexcept
    {
        return mCopyCtors;
    }

    [[nodiscard]] constexpr int Moves() const noexcept
    {
        return mMoves;
    }

    [[nodiscard]] constexpr int Copies() const noexcept
    {
        return mCopies;
    }

    [[nodiscard]] constexpr int Dtors() const noexcept
    {
        return mDtors;
    }

private:
    int mCtors = 0;
    int mMoveCtors = 0;
    int mCopyCtors = 0;
    int mMoves = 0;
    int mCopies = 0;
    int mDtors = 0;

    friend class Logger;
};

class Logger
{
public:
    Logger(Log&log) : mLog(log){++mLog.mCtors;}
    Logger(const Logger& other) : mLog(other.mLog) {++mLog.mCopyCtors;}
    Logger(Logger&& other) noexcept : mLog(other.mLog) {++mLog.mMoveCtors;}
    Logger& operator=(const Logger& other) { ++mLog.mCopies; return *this;}
    Logger& operator=(Logger&& other) noexcept { ++mLog.mMoves; return *this;}
    ~Logger() {++mLog.mDtors;}
private:
    Log& mLog;
};

}
