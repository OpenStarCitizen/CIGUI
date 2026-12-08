#pragma once

union TPaintObjectHandle
{
	TPaintObjectHandle()
		: value(0)
	{
	}

	explicit TPaintObjectHandle(const uint32 v)
		: value(v)
	{
	}

	bool operator==(const TPaintObjectHandle& other) const
	{
		return value == other.value;
	}

	bool operator!=(const TPaintObjectHandle& other) const
	{
		return value != other.value;
	}

	uint16 id[2];
	uint32 value;
};
