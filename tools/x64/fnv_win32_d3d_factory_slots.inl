    NiD3DShaderFactory();
    ~NiD3DShaderFactory() override;

    // 010F0CC4: slots 2-15. Directory and version slots follow in the header.
    NiShader* RetrieveShader(const char*, unsigned, bool) override;
    NiShader* FindShader(const char*, unsigned) override;
    bool ReleaseShaderFromLibrary(NiShader*) override;
    bool ReleaseShaderByName(const char*, unsigned) override;
    void InsertShader(NiShader*, unsigned) override;
    void RemoveShader(const char*, unsigned) override;
    void RemoveAllShaders() override;
    bool IsDefaultImplementation(NiShader*) override;
    void InsertLibrary(NiShaderLibrary*) override;
    NiShaderLibrary* FindLibrary(const char*) override;
    void RemoveLibrary(const char*) override;
    void RemoveAllLibraries() override;
    NiShaderLibrary* GetFirstLibrary() override;
    NiShaderLibrary* GetNextLibrary() override;
