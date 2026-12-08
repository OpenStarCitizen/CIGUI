#include "StdAfx.h"
#include "PaintCommandBuffer.h"

#include <cstring>

SPaintCommandBuffer::SPaintCommandBuffer()
	: m_curReadPos(0)
	, m_curWritePos(0)
	, m_currEndPos(0)
	, m_index(-1)
{
}

SPaintCommandBuffer::~SPaintCommandBuffer()
{
}

void SPaintCommandBuffer::Reset(size_t initialSize)
{
	m_curReadPos = 0;
	m_curWritePos = 0;
	const size_t targetSize = initialSize != 0 ? initialSize : 2048;
	m_rawData.reserve(targetSize);
	if (!m_rawData.empty())
	{
		std::memset(m_rawData.data(), 0, m_rawData.size());
	}
}

void SPaintCommandBuffer::Clear()
{
	m_curReadPos = 0;
	m_curWritePos = 0;
	m_rawData.clear();
	m_rawData.shrink_to_fit();
}

size_t SPaintCommandBuffer::Capacity() const
{
	return m_rawData.capacity();
}

void SPaintCommandBuffer::ResetReadPos()
{
	m_curReadPos = 0;
}

size_t SPaintCommandBuffer::GetReadPos() const
{
	CRY_ASSERT(IsAligned(m_curReadPos));
	return m_curReadPos;
}

uint8* SPaintCommandBuffer::GetReadPosPtr()
{
	CRY_ASSERT(m_curReadPos < Size());
	CRY_ASSERT(IsAligned(m_curReadPos));
	if (Size() == 0)
	{
		return nullptr;
	}
	return &m_rawData[m_curReadPos];
}

void SPaintCommandBuffer::Skip(size_t cellSize, bool align)
{
	CRY_ASSERT(IsAligned(m_curReadPos));
	if (align)
	{
		cellSize = Align(cellSize);
	}
	CRY_ASSERT(m_curReadPos + cellSize <= Size());
	m_curReadPos += cellSize;
}

void SPaintCommandBuffer::Grow(size_t size)
{
	const size_t bufSize = m_rawData.size();
	const size_t writePos = m_curWritePos;
	CRY_ASSERT(writePos <= bufSize);
	if (writePos + size > bufSize)
	{
		m_rawData.resize(bufSize + size);
	}
}

size_t SPaintCommandBuffer::Align(size_t size) const
{
	return (size + 3) & ~static_cast<size_t>(3);
}

bool SPaintCommandBuffer::IsAligned(size_t pos) const
{
	return (pos & 3) == 0;
}

void SPaintCommandBuffer::WriteBuffer(const void* pData, size_t size)
{
	CRY_ASSERT(IsAligned(m_curWritePos));
	if (pData != nullptr && size != 0)
	{
		WriteArg<size_t>(size);
		const size_t alignedSize = Align(size);
		Grow(alignedSize);
		std::memcpy(&m_rawData[m_curWritePos], pData, size);
		m_curWritePos += alignedSize;
	}
	else
	{
		WriteArg<size_t>(0);
	}
}
