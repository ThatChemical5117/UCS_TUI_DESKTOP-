#pragma once


class Application
{
public:
	// User defines these methods to setup the classes
	virtual void Init() = 0;
	virtual void Run() = 0;
	virtual void CleanUp() = 0;

	void Start();

	// Implement these
	bool ApplicationShouldClose();
	void Close();
private:
	bool m_shouldAppClose { false };
};
