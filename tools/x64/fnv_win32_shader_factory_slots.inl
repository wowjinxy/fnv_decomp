// 010A2164: slots 0/1 are the deleting destructor and NiRefObject::DeleteThis.
    NiShaderFactory();
    virtual ~NiShaderFactory();
    virtual NiShader* RetrieveShader(const char*, unsigned, bool);
    virtual NiShader* FindShader(const char*, unsigned);
    virtual bool ReleaseShaderFromLibrary(NiShader*);
    virtual bool ReleaseShaderByName(const char*, unsigned);
    virtual void InsertShader(NiShader*, unsigned);
    virtual void RemoveShader(const char*, unsigned);
    virtual void RemoveAllShaders();
    virtual bool IsDefaultImplementation(NiShader*);
    virtual void InsertLibrary(NiShaderLibrary*);
    virtual NiShaderLibrary* FindLibrary(const char*);
    virtual void RemoveLibrary(const char*);
    virtual void RemoveAllLibraries();
    virtual NiShaderLibrary* GetFirstLibrary();
    virtual NiShaderLibrary* GetNextLibrary();

    // All twelve entries from +0x40 through +0x6c point to _purecall.
    virtual unsigned GetMinorPixelShaderVersion(unsigned) = 0;
    virtual unsigned GetMajorPixelShaderVersion(unsigned) = 0;
    virtual unsigned CreatePixelShaderVersion(unsigned, unsigned) = 0;
    virtual unsigned GetMinorVertexShaderVersion(unsigned) = 0;
    virtual unsigned GetMajorVertexShaderVersion(unsigned) = 0;
    virtual unsigned CreateVertexShaderVersion(unsigned, unsigned) = 0;
    virtual const char* GetRendererString() = 0;
    virtual const char* GetFirstProgramDirectory(void*&) = 0;
    virtual const char* GetNextProgramDirectory(void*&) = 0;
    virtual void AddProgramDirectory(const char*) = 0;
    virtual void RemoveProgramDirectory(const char*) = 0;
    virtual void RemoveAllProgramDirectories() = 0;
