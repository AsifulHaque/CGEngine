# CGEngine
Console Graphics Engine (written in C++)

## Important Notes:
- If using Windows 11 or any updated version of the windows that use 'Tabbed' terminal ui, manually change the 'Terminal' Settings (Either from `Settings>System>Advanced` or from terminal>settings):
    - from `Let Windows Decide`
    - to `Windows Console Host`
Reason: The modern 'tabbed' terminal ui ignores some of the windows api calls to set size and other styles of the console, which causes issues with the program's screen size calculations, resulting in either 'overflow' or 'clipping'.
