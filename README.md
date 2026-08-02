# DataSetEditor

DataSetEditor is a graphical editor for XML based dataset files used by dbUnit.

![](image.png)

## Building

You should be able to build DataSetEditor on many plattforms by using [CMake](http://www.cmake.org):

```bash
cd dataseteditor
cmake ./
make
```

To create packages for your platform additionally:
```
cpack [-G <package type>]
```
followed by optional package type you would like to create.
