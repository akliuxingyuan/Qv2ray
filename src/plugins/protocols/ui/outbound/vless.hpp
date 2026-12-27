#pragma once

#include "CommonTypes.hpp"
#include "QvGUIPluginInterface.hpp"
#include "ui_vless.h"

class VlessOutboundEditor
    : public Qv2rayPlugin::QvPluginEditor
    , private Ui::vlessOutEditor
{
    Q_OBJECT

  public:
    explicit VlessOutboundEditor(QWidget *parent = nullptr);

    void SetHostAddress(const QString &addr, int port) override
    {
        vless.address = addr;
        vless.port = port;
    }
    QPair<QString, int> GetHostAddress() const override
    {
        return { vless.address, vless.port };
    }

    void SetContent(const QJsonObject &content) override
    {
        this->content = content;
        PLUGIN_EDITOR_LOADING_SCOPE({
            vless = VLESSServerObject::fromJson(content);
            vLessIDTxt->setText(vless.id);
            vLessSecurityCombo->setCurrentText(vless.encryption);
            flowCombo->setCurrentText(vless.flow);
        })
    }

    const QJsonObject GetContent() const override
    {
        return vless.toJson();
    }

  protected:
    void changeEvent(QEvent *e) override;

  private:
    VLESSServerObject vless;

  private slots:
    void on_flowCombo_currentTextChanged(const QString &arg1);
    void on_vLessIDTxt_textEdited(const QString &arg1);
    void on_vLessSecurityCombo_currentTextChanged(const QString &arg1);
};
