using UnityEngine;
using System.IO.Ports;

public class ArduinoColorReceiver : MonoBehaviour
{
    public string portName = "COM3";     // Change to your port
    public int baudRate = 9600;

    public Renderer cubeRenderer;        // Assign cube here

    private SerialPort serial;

    // Your color list
    private Color[] colors = { Color.red, Color.green, Color.blue, Color.yellow };

    void Start()
    {
        serial = new SerialPort(portName, baudRate);
        serial.ReadTimeout = 20;
        serial.Open();

        if (cubeRenderer == null)
            cubeRenderer = GetComponent<Renderer>();
    }

    void Update()
    {
        if (!serial.IsOpen) return;

        try
        {
            string colorName = serial.ReadLine().Trim();
            ApplyColor(colorName);
        }
        catch { }
    }

    void ApplyColor(string colorName)
    {
        switch (colorName)
        {
            case "Red":
                cubeRenderer.material.color = colors[0]; // Color.red
                break;

            case "Green":
                cubeRenderer.material.color = colors[1]; // Color.green
                break;

            case "Blue":
                cubeRenderer.material.color = colors[2]; // Color.blue
                break;

            case "Yellow":
                cubeRenderer.material.color = colors[3]; // Color.yellow
                break;

            case "White":
                cubeRenderer.material.color = Color.white;
                break;

            case "Off":
                cubeRenderer.material.color = Color.black;
                break;
        }
    }

    void OnApplicationQuit()
    {
        if (serial != null && serial.IsOpen)
            serial.Close();
    }
}