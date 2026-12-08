#pragma once

#include <cstring>
#include <vector>

struct SPaintCommandBuffer
{
	SPaintCommandBuffer();
	~SPaintCommandBuffer();

	void Reset(size_t initialSize = 2048);
	void Clear();
	size_t Capacity() const;
	size_t Size() const { return m_curWritePos; }

	void ResetReadPos();
	size_t GetReadPos() const;
	uint8* GetReadPosPtr();
	void Skip(size_t cellSize, bool align = false);

	void Grow(size_t size);
	size_t Align(size_t size) const;
	bool IsAligned(size_t pos) const;

	void WriteBuffer(const void* pData, size_t size);

	template<typename T>
	void WriteArg(const T& arg)
	{
		CRY_ASSERT(IsAligned(m_curWritePos));
		const size_t cellSize = Align(sizeof(T));
		Grow(cellSize);
		*reinterpret_cast<T*>(&m_rawData[m_curWritePos]) = arg;
		m_curWritePos += cellSize;
	}

	template<typename T>
	void WriteBuffer(const T* pData, size_t count)
	{
		WriteBuffer(static_cast<const void*>(pData), count * sizeof(T));
	}

	template<typename T>
	T* ReadBuffer()
	{
		const size_t size = Read<size_t>();
		if (size != 0)
		{
			uint8* pPos = GetReadPosPtr();
			Skip(size, true);
			return reinterpret_cast<T*>(pPos);
		}
		return nullptr;
	}

	template<typename T>
	T Read()
	{
		const size_t readPos = m_curReadPos;
		const size_t cellSize = Align(sizeof(T));
		CRY_ASSERT(IsAligned(readPos));
		CRY_ASSERT(readPos + cellSize <= Size());
		const T result = *reinterpret_cast<const T*>(&m_rawData[readPos]);
		m_curReadPos += cellSize;
		return result;
	}

	size_t m_curReadPos;
	size_t m_curWritePos;
	size_t m_currEndPos;
	int m_index;
	std::vector<uint8> m_rawData;
};
