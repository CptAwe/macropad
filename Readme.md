# MacroPad

A custom, open source macro pad based on the Sparkfun Micro Pro 5V/16MHz and the [Nicohood HID](https://github.com/NicoHood/HID) library

![alt text](readme_files/image.png)


## Pins Layout

<table><tbody>
  <tr>
    <td>5V</td>
    <td>15</td>
    <td>14</td>
    <td>16</td>
    <td>10</td>
  </tr>
  <tr>
    <td>GND</td>
    <td>8</td>
    <td>7</td>
    <td>6</td>
    <td>A0</td>
  </tr>
  <tr>
    <td></td>
    <td>5</td>
    <td>4</td>
    <td>3</td>
    <td></td>
  </tr>
  <tr>
    <td colspan="2"></td>
    <td>2</td>
    <td colspan="2"></td>
  </tr>
</tbody>
</table>

## Programmer Pin Layout

This was designed to let the μC be programmed by USBasp

<table><tbody>
  <tr>
    <td>GND</td>
    <td>RST</td>
  </tr>
  <tr>
    <td>MOSI</td>
    <td>SCK</td>
  </tr>
  <tr>
    <td>VCC</td>
    <td>MISO</td>
  </tr>
</tbody>
</table>
