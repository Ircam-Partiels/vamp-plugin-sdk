/* -*- c-basic-offset: 4 indent-tabs-mode: nil -*-  vi:set ts=8 sts=4 sw=4: */

/*
    Vamp

    An API for audio analysis and feature extraction plugins.

    Centre for Digital Music, Queen Mary, University of London.
    Copyright 2006-2015 Chris Cannam and QMUL.
  
    Permission is hereby granted, free of charge, to any person
    obtaining a copy of this software and associated documentation
    files (the "Software"), to deal in the Software without
    restriction, including without limitation the rights to use, copy,
    modify, merge, publish, distribute, sublicense, and/or sell copies
    of the Software, and to permit persons to whom the Software is
    furnished to do so, subject to the following conditions:

    The above copyright notice and this permission notice shall be
    included in all copies or substantial portions of the Software.

    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
    EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
    MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
    NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS BE LIABLE FOR
    ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF
    CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION
    WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

    Except as contained in this notice, the names of the Centre for
    Digital Music; Queen Mary, University of London; and Chris Cannam
    shall not be used in advertising or otherwise to promote the sale,
    use or other dealings in this Software without prior written
    authorization.
*/

#ifndef VAMP_FILES_H
#define VAMP_FILES_H

#include <vector>
#include <string>

/**
 * This is a private implementation class for the Vamp Host SDK.
 */
class Files
{
public:
    static std::vector<std::string> listLibraryFiles();

    /**
     * Return the names of the plugin bundles (with the bundle
     * extension) in the given directory.
     */
    static std::vector<std::string> listBundles(std::string dir);

    /**
     * Return the path of the library file within a plugin bundle.
     * If the path does not refer to a bundle, return it unchanged.
     */
    static std::string getBundleLibraryPath(std::string const& path);

    /**
     * Return the path of the resources directory within a plugin
     * bundle. If the path does not refer to a bundle, return it
     * unchanged.
     */
    static std::string getBundleResourcesPath(std::string const& path);

    struct Filter {
        enum { All, Matching, NotMatching } type;
        std::vector<std::string> libraryNames;
        Filter() : type(All) { }
    };
    static std::vector<std::string> listLibraryFilesMatching(Filter);

#ifdef __APPLE__
    static bool ignoreQuarantine;
    static std::vector<std::string> quarantineExemptDirectories;
#endif
    static void *loadLibrary(std::string filename);
    static void unloadLibrary(void *);
    static void *lookupInLibrary(void *, const char *symbol);

    static std::string lcBasename(std::string path);
    static std::string splicePath(std::string a, std::string b);
    static std::vector<std::string> listFiles(std::string dir, std::string ext);

    static bool isNonNative32Bit();
    static bool getEnvUtf8(std::string variable, std::string &value);
    
    static std::string getCurrentWorkingDirectory();
    static bool setCurrentWorkingDirectory(std::string const& path);
};

#endif

    
