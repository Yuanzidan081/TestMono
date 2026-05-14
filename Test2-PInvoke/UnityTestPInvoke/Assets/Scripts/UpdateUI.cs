using System.Collections;
using System.Collections.Generic;
using UnityEngine;
using UnityEngine.UI;
using TMPro;

public class UpdateUI : MonoBehaviour
{
    // private Text text;
    private TMP_Text text;
    private int number = 0;
    void Awake()
    {
        text = GetComponent<TMP_Text>();
        StartCoroutine(UpdateNumber());
    }

    IEnumerator UpdateNumber()
    {
        while (true)
        {
            text.text = number.ToString();
            number = CppInterface.Add(number, 1);
            yield return new WaitForSeconds(0.1f);
        }
    }
}
